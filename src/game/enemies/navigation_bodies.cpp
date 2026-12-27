/*
 * SoftTriangle and SoftBall: bodies made of 3 and of 12 points that are held together by their distances. The functions of
 * the two follow each other in the same order; navigation_bodies.h explains how they work together.
 */
/* matching device: with the class Vector the compiler adds up the addresses of the points in another order. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/enemies/navigation_bodies.h"
#include "game/enemies/navigation_debug.h"
#include "game/enemies/navigation_math.h"

enum { TRIANGLE_POINTS = 3, BALL_POINTS = 12, BALL_PAIRS = 66 };

/* The first wall that a line or a moving ball touches. */
struct WallHit {
    Vector point, normal;
    s32 unknown_20[3];
    b8 found;                   /* 0x2C */
};

/* A corner of the form that a body begins with. */
struct Corner {
    Vector position;
    Corner(f32 x, f32 y, f32 z) { position = (Floats)makeVector(x, y, z, 1.0f); }
};

extern "C" {
/* { 1, 0, 0 }: for each corner the other end of the edge that SoftTriangle_collide checks. The edge between the corners 1 and
 * 2 is never checked, probably by mistake: 1, 2, 0 would be all three. */
extern const s8 softTriangle_edgeEnd[TRIANGLE_POINTS];

void *memset(void *, s32, u32);
/* The wall between two points: for a line, and for a ball with a radius. finder: the object that asks. */
void LineHit_construct(WallHit *hit, Vector from, Vector to, void *finder, s32, s32);
void LineHit_constructThick(WallHit *hit, u128 from, u128 to, void *finder, s32, u8, f32 radius);
u128 simd_withW(u128 xyz, f32 w);
}

/* A stored vector as one number of 128 bits: loaded and stored in the general registers. */
static inline u128 &bitsOf(Floats &v) { return *(u128 *)&v; }
static inline const u128 &bitsOf(const Floats &v) { return *(const u128 *)&v; }

/* isDifferent. matching device: `after` counts as written here, so that the next store to it stays behind the comparison. */
#define IS_DIFFERENT(different, a, b, after) \
    asm("sltu %0,$0,%2" : "=r"(different), "=r"(after) : "r"(nameDifference(a, b)))

/* withW. matching device: two forms that differ only in the types of the steps, for the registers of SoftBall_getMatrix. */
static inline u128 withW1(u128 v, f32 w)
{
    m2c_ee_v4si upper;
    asm("ppacw %0,%1,%2" : "=r"(upper) : "r"(w), "r"((m2c_ee_v4si)v));
    upper = __builtin_mips5900_prot3w(upper);
    m2c_ee_v2di result = __builtin_mips5900_pcpyld((m2c_ee_v2di)upper, (m2c_ee_v2di)v);
    return (u128)result;
}

static inline u128 withW2(u128 v, f32 w)
{
    m2c_ee_v4si words;
    asm("ppacw %0,%1,%2" : "=r"(words) : "r"(w), "r"(v));
    words = __builtin_mips5900_prot3w(words);
    words = (m2c_ee_v4si)__builtin_mips5900_pcpyld((m2c_ee_v2di)words, (m2c_ee_v2di)v);
    return (u128)words;
}

/* ---- what both bodies do with their points ---- */

static inline void movePoints(SoftPoint *point, s32 count)
{
    for (s32 i = count - 1; i >= 0; --i, ++point)
        point->position = add(point->position, point->velocity);
}

static inline void setVelocities(SoftPoint *point, s32 count, Vector velocity)
{
    Floats *place = &point->velocity;
    for (s32 i = count - 1; i >= 0; --i, place += sizeof(SoftPoint) / sizeof(Floats))
        *place = velocity;
}

static inline void addVelocities(SoftPoint *point, s32 count, Vector velocity)
{
    for (s32 i = count - 1; i >= 0; --i, ++point)
        point->velocity = add(point->velocity, velocity);
}

/* The way that a rotation about the center takes a point in one frame. */
static inline Floats spinVelocity(const NavMatrix &rotation, Floats position)
{
    return subtract(rotate(rotation, position), position);
}

static inline void setSpins(SoftPoint *point, s32 count, const NavMatrix &rotation)
{
    for (s32 i = count - 1; i >= 0; --i, ++point)
        point->velocity = spinVelocity(rotation, point->position);
}

static inline void addSpins(SoftPoint *point, s32 count, const NavMatrix &rotation)
{
    for (s32 i = count - 1; i >= 0; --i, ++point)
        point->velocity = add(point->velocity, spinVelocity(rotation, point->position));
}

/* Lines from the points along their velocities, from red to blue, and the numbers of the points. The center is not added:
 * the drawing stands around the origin of the stage. */
static inline __attribute__((always_inline)) void drawPoints(const SoftPoint *points, s32 count)
{
    DbgDraw &draw = debugDraw();
    DbgDraw_setDepthWrite(&draw, 1);
    DbgDraw_setDepthTest(&draw, 1);
    for (s32 i = 0; i < count; ++i) {
        Floats start = points[i].position;
        Floats end = add(start, points[i].velocity);
        /* matching device: the halves of the colors are packed in the order of retail. */
        f32 zero = 0.0f, one = 1.0f;
        u128 blueZW = m2c_ee_ppacw_bits(one, one);
        u128 blueXY = m2c_ee_ppacw_bits(zero, zero);
        u128 redXY = m2c_ee_ppacw_bits(zero, one);
        u128 redZW = m2c_ee_ppacw_bits(one, zero);
        Floats blue = (Floats)m2c_ee_ppacw(blueZW, blueXY);
        Floats red = (Floats)m2c_ee_ppacw(redZW, redXY);
        DbgDraw_addLine(&draw, start, red, end, blue);
    }
    for (s32 i = 0; i < count; ++i)
        DbgDraw_addText(&draw, points[i].position, "%x", i);
}

/* matching device: a comparison with its answer in a register. */
static inline bool isLess(f32 a, f32 b) { return a < b; }

/* Moves two points along their connection, each by the same way: the error of their distance times strength. */
static inline void correctDistance(SoftBall *self, s32 a, s32 b, f32 distance, f32 strength)
{
    Floats between = subtract(self->points[b].position, self->points[a].position);
    f32 error = distance - length(between);
    between = scale(between, error * strength);
    self->points[a].position = subtract(self->points[a].position, between);
    self->points[b].position = add(self->points[b].position, between);
}

extern "C" {

/* ---- SoftTriangle ---- */

/* Begins with the corners (-1, 0, 0), (1, 0, 0) and (0, 0, 1), turned and scaled by the matrix, at its position and at rest. */
void SoftTriangle_place(SoftTriangle *self, const NavMatrix *matrix)
{
    static const Corner corners[TRIANGLE_POINTS] = {
        Corner(-1.0f, 0.0f, 0.0f),
        Corner(1.0f, 0.0f, 0.0f),
        Corner(0.0f, 0.0f, 1.0f),
    };
    for (s32 i = 0; i < TRIANGLE_POINTS; ++i) {
        self->points[i].position = (Floats)withW(rotate(*matrix, corners[i].position), 1.0f);
        self->points[i].velocity = vuUnitW;
    }
    self->previousCenter = self->center = (Floats)withW(bitsOf(matrix->position), 1.0f);
    self->wall = (Floats)makeVector(0.0f, 0.0f, 0.0f, 0.0f);
    self->base = length(subtract(self->points[0].position, self->points[1].position));
    self->side = length(subtract(self->points[0].position, self->points[2].position));
    self->radius = length(self->points[0].position);
}

/* Moves each point by its velocity of one frame. */
void SoftTriangle_move(SoftTriangle *self)
{
    movePoints(self->points, TRIANGLE_POINTS);
}

/* Moves the whole body, without a velocity. Not used. */
void SoftTriangle_shift(SoftTriangle *self, Vector offset)
{
    self->center = (Floats)withW(add(self->center, offset), 1.0f);
}

/* Not used. */
void SoftTriangle_setVelocity(SoftTriangle *self, Vector velocity)
{
    setVelocities(self->points, TRIANGLE_POINTS, velocity);
}

/* Also used for gravity. */
void SoftTriangle_addVelocity(SoftTriangle *self, Vector velocity)
{
    addVelocities(self->points, TRIANGLE_POINTS, velocity);
}

/* Makes the body turn by this rotation in each frame. A velocity that it had is lost, so this comes before addVelocity. */
void SoftTriangle_setSpin(SoftTriangle *self, const NavMatrix *rotation)
{
    setSpins(self->points, TRIANGLE_POINTS, *rotation);
}

/* Not used. */
void SoftTriangle_addSpin(SoftTriangle *self, const NavMatrix *rotation)
{
    addSpins(self->points, TRIANGLE_POINTS, *rotation);
}

/*
 * Brings the points back to their distances: each side is corrected once, by 4 % of its error at each end, so it takes some
 * frames. Then the middle of the base becomes the center again.
 */
void SoftTriangle_keepShape(SoftTriangle *self)
{
    Vector &left = self->points[0].position, &right = self->points[1].position, &third = self->points[2].position;

    /* matching device: the three steps share their variables. */
    Floats between = subtract(right, left);
    f32 error = self->base - length(between);
    between = scale(between, error * 0.04f);
    left = subtract(left, between);
    right = add(right, between);

    between = subtract(third, left);
    error = self->side - length(between);
    between = scale(between, error * 0.04f);
    left = subtract(left, between);
    third = add(third, between);

    between = subtract(third, right);
    error = self->side - length(between);
    between = scale(between, error * 0.04f);
    right = subtract(right, between);
    third = add(third, between);

    Floats half = scale(add(left, right), 0.5f);
    /* matching device: kept as a quadword, so that it has a register of its own across the loop. */
    u128 middle = (u128)half;
    for (s32 i = 0; i < TRIANGLE_POINTS; ++i)
        self->points[i].position = subtract(self->points[i].position, (Floats)middle);
    self->center = (Floats)withW(add(self->center, (Floats)middle), 1.0f);
}

/* Takes over the positions of the next frame. The way from the old to the new positions becomes the velocity: so it changes
 * by itself when keepShape or collide have moved a point. */
void SoftTriangle_follow(SoftTriangle *self, const SoftTriangle *next)
{
    for (s32 i = 0; i < TRIANGLE_POINTS; ++i) {
        self->points[i].velocity = subtract(add(next->points[i].position, next->center),
                                            add(self->points[i].position, self->center));
        bitsOf(self->points[i].position) = bitsOf(next->points[i].position);
    }
    bitsOf(self->previousCenter) = bitsOf(self->center);
    self->center = (Floats)withW(bitsOf(next->center), 1.0f);
}

/* Empty for the triangle, and not used; SoftBall_bounceOffFloor stands at the same place among the functions of the ball. */
s32 SoftTriangle_bounceOffFloor(SoftTriangle *)
{
    return 0;
}

/*
 * Looks for walls: first with a ball around the center on its way since the last frame, then, if there is one, along the
 * edges. With bounce, a point that touches is reflected with 3/4 of its speed: its position in `before` becomes the place
 * where it touched, its own lies from there in the new direction. SoftTriangle_follow makes the new velocity of the two.
 * Returns a set of the points that touched, one bit for each.
 */
s32 SoftTriangle_collide(SoftTriangle *self, SoftTriangle *before, bool bounce, void *finder, u8 unknown)
{
    s32 touched = 0;
    WallHit hit;
    u128 to = bitsOf(self->center), from = bitsOf(self->previousCenter);
    LineHit_constructThick(&hit, from, to, finder, 0, unknown, self->radius);
    s32 result = 0;
    if (hit.found) {
        Floats normal = hit.normal;
        bitsOf(self->wall) = simd_withW((u128)normal, -dot(normal, hit.point));
        s64 isWall;
        IS_DIFFERENT(isWall, bitsOf(self->wall), makeVector(0.0f, 0.0f, 0.0f, 0.0f), result);
        result = 0;
        if (isWall) {
            for (s32 i = 0; i < TRIANGLE_POINTS; ++i) {
                WallHit edgeHit;
                Floats start = self->points[i].position;
                Floats end = self->points[softTriangle_edgeEnd[i]].position;
                Floats center = self->center;
                Floats edge = subtract(end, start);
                /* The line is twice as long as the edge: it begins one length behind the other end. */
                Vector lineStart, lineEnd;
                lineStart = add(add(end, center), edge);
                lineEnd = add(start, center);
                LineHit_construct(&edgeHit, lineStart, lineEnd, finder, 0, 0);
                if (edgeHit.found) {
                    touched |= 1 << i;
                    if (bounce) {
                        Floats way = subtract(add(self->points[i].position, self->center),
                                              add(before->points[i].position, before->center));
                        f32 speed = length(way) * 0.75f;
                        Floats direction = normalized(way);
                        Floats facing = (Floats)withW(bitsOf(edgeHit.normal), 1.0f);
                        f32 across = dot(facing, direction);
                        Floats back = normalized(subtract(scale(facing, across + across), direction));
                        self->points[i].position = subtract(subtract(edgeHit.point, scale(back, speed)), self->center);
                        before->points[i].position = subtract(edgeHit.point, before->center);
                    }
                }
            }
            result = touched;
        }
    }
    return result;
}

/* Debug drawing. Not used. */
void SoftTriangle_draw(const SoftTriangle *self)
{
    drawPoints(self->points, TRIANGLE_POINTS);
}

/* The rotation and position of the body now, without its size: x along the base, z toward the third point. */
void SoftTriangle_getMatrix(const SoftTriangle *self, NavMatrix *matrix)
{
    Floats second = self->points[1].position;
    Floats first = self->points[0].position;
    Floats x = normalized(subtract(second, first));
    u128 xBits = (u128)x;
    Floats middle = scale(add(first, second), 0.5f);
    Floats toThird = normalized(subtract(self->points[2].position, middle));
    Floats y = normalized(cross(x, toThird));
    Floats z = cross(y, x);
    u128 axisX = withW(xBits, 0.0f);
    u128 axisY = withW(y, 0.0f);
    u128 axisZ = withW(z, 0.0f);
    u128 position = withW(bitsOf(self->center), 1.0f);
    matrix->axis[0] = (Floats)axisX;
    matrix->axis[1] = (Floats)axisY;
    matrix->axis[2] = (Floats)axisZ;
    matrix->position = (Floats)position;
}

/* ---- SoftBall ---- */

/* The other eleven corners for each corner: five at the near distance, five at the middle one and the opposite one, ... */
extern const s8 softBall_partners[BALL_POINTS][BALL_POINTS - 1];
const s8 softBall_partners[BALL_POINTS][BALL_POINTS - 1] = {
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 },
    { 0, 5, 10, 6, 2, 4, 9, 11, 7, 3, 8 },
    { 0, 1, 6, 7, 3, 5, 10, 11, 8, 4, 9 },
    { 0, 2, 7, 8, 4, 1, 6, 11, 9, 5, 10 },
    { 0, 3, 8, 9, 5, 2, 7, 11, 10, 1, 6 },
    { 0, 4, 9, 10, 1, 3, 8, 11, 6, 2, 7 },
    { 1, 10, 11, 7, 2, 5, 9, 8, 3, 0, 4 },
    { 2, 6, 11, 8, 3, 1, 10, 9, 4, 0, 5 },
    { 3, 7, 11, 9, 4, 2, 6, 10, 5, 0, 1 },
    { 4, 8, 11, 10, 5, 3, 7, 6, 1, 0, 2 },
    { 1, 5, 9, 11, 6, 0, 4, 8, 7, 2, 3 },
    { 6, 10, 9, 8, 7, 1, 5, 4, 3, 2, 0 },
};
/* ... and the number of the pair that the two make, 0 to 65. */
extern const s8 softBall_pairs[BALL_POINTS][BALL_POINTS - 1];
const s8 softBall_pairs[BALL_POINTS][BALL_POINTS - 1] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 },
    { 0, 14, 19, 15, 11, 13, 18, 20, 16, 12, 17 },
    { 1, 11, 24, 25, 21, 23, 28, 29, 26, 22, 27 },
    { 2, 21, 33, 34, 30, 12, 32, 37, 35, 31, 36 },
    { 3, 30, 41, 42, 38, 22, 40, 44, 43, 13, 39 },
    { 4, 38, 48, 49, 14, 31, 47, 50, 45, 23, 46 },
    { 15, 54, 55, 51, 24, 45, 53, 52, 32, 5, 39 },
    { 25, 51, 59, 56, 33, 16, 58, 57, 40, 6, 46 },
    { 34, 56, 62, 60, 41, 26, 52, 61, 47, 7, 17 },
    { 42, 60, 64, 63, 48, 35, 57, 53, 18, 8, 27 },
    { 19, 49, 63, 65, 54, 9, 43, 61, 58, 28, 36 },
    { 55, 65, 64, 62, 59, 20, 50, 44, 37, 29, 10 },
};

/* Begins with the corners of an icosahedron, all 1 away from the center, turned and scaled by the matrix, and at rest. */
void SoftBall_place(SoftBall *self, const NavMatrix *matrix)
{
    static const Corner corners[BALL_POINTS] = {
        Corner(0.0f, 1.0f, 0.0f),
        Corner(0.0f, 0.4472136f, 0.8944272f),
        Corner(0.8506508f, 0.4472136f, 0.27639320f),
        Corner(0.5257311f, 0.4472136f, -0.72360680f),
        Corner(-0.5257311f, 0.4472136f, -0.72360680f),
        Corner(-0.8506508f, 0.4472136f, 0.27639320f),
        Corner(0.5257311f, -0.4472136f, 0.72360680f),
        Corner(0.8506508f, -0.4472136f, -0.27639320f),
        Corner(0.0f, -0.4472136f, -0.8944272f),
        Corner(-0.8506508f, -0.4472136f, -0.27639320f),
        Corner(-0.5257311f, -0.4472136f, 0.72360680f),
        Corner(0.0f, -1.0f, 0.0f),
    };
    for (s32 i = 0; i < BALL_POINTS; ++i) {
        self->points[i].position = (Floats)withW(rotate(*matrix, corners[i].position), 1.0f);
        self->points[i].velocity = vuUnitW;
    }
    self->previousCenter = self->center = (Floats)withW(bitsOf(matrix->position), 1.0f);
    self->wall = (Floats)makeVector(0.0f, 0.0f, 0.0f, 0.0f);
    self->radius = length(self->points[0].position);
    self->nearDistance = length(subtract(self->points[0].position, self->points[1].position));
    self->middleDistance = length(subtract(self->points[0].position, self->points[6].position));
    self->farDistance = length(subtract(self->points[0].position, self->points[11].position));
    self->axes[0] = &self->points[0].position;
    self->axes[1] = &self->points[1].position;
    self->axes[2] = &self->points[5].position;
    self->contacts = 0;
    self->turns = 0;
}

/* Moves each point by its velocity of one frame. */
void SoftBall_move(SoftBall *self)
{
    movePoints(self->points, BALL_POINTS);
}

/* Moves the whole body, without a velocity. */
void SoftBall_shift(SoftBall *self, Vector offset)
{
    self->center = (Floats)withW(add(self->center, offset), 1.0f);
}

/* Not used. */
void SoftBall_setVelocity(SoftBall *self, Vector velocity)
{
    setVelocities(self->points, BALL_POINTS, velocity);
}

/* Also used for gravity. */
void SoftBall_addVelocity(SoftBall *self, Vector velocity)
{
    addVelocities(self->points, BALL_POINTS, velocity);
}

/* Makes the body turn by this rotation in each frame. A velocity that it had is lost, so this comes before addVelocity. */
void SoftBall_setSpin(SoftBall *self, const NavMatrix *rotation)
{
    setSpins(self->points, BALL_POINTS, *rotation);
}

/* Turns something that came to lie askew upright, a little in each frame. */
void SoftBall_addSpin(SoftBall *self, const NavMatrix *rotation)
{
    addSpins(self->points, BALL_POINTS, *rotation);
}

/*
 * Brings the points back to their distances: each of the 66 pairs is corrected once, by the part `strength` of its error at
 * each end. The owners call it 3 or 10 times in a frame. Then the middle of the body becomes the center again.
 */
void SoftBall_keepShape(SoftBall *self, f32 strength)
{
    s8 done[BALL_PAIRS];        /* for each pair: 1 when it had its turn */
    memset(done, 0, sizeof(done));
    for (s32 n = 0; n < BALL_POINTS; ++n) {
        /* The corner 0, then its partners; these are the corners 1 to 11 in order. */
        s32 i = 0;
        if (n)
            i = softBall_partners[0][n - 1];
        for (s32 k = 0; k < 5; ++k) {
            /* matching device: one variable for the pair and then for the partner. */
            s32 index = softBall_pairs[i][k];
            if (done[index])
                continue;
            done[index] = 1;
            index = softBall_partners[i][k];
            correctDistance(self, i, index, self->nearDistance, strength);
        }
        for (s32 k = 5; k < 10; ++k) {
            s32 index = softBall_pairs[i][k];
            if (done[index])
                continue;
            done[index] = 1;
            index = softBall_partners[i][k];
            correctDistance(self, i, index, self->middleDistance, strength);
        }
        s32 index = softBall_pairs[i][10];
        if (done[index])
            continue;
        done[index] = 1;
        index = softBall_partners[i][10];
        correctDistance(self, i, index, self->farDistance, strength);
    }
    Floats half = scale(add(self->points[0].position, self->points[11].position), 0.5f);
    /* matching device: kept as a quadword, so that it has a register of its own across the loop. */
    u128 middle = (u128)half;
    for (s32 i = 0; i < BALL_POINTS; ++i)
        self->points[i].position = subtract(self->points[i].position, (Floats)middle);
    self->center = (Floats)withW(add(self->center, (Floats)middle), 1.0f);
}

/* Takes over the positions of the next frame, as SoftTriangle_follow, and counts a sharp turn of the center. */
void SoftBall_follow(SoftBall *self, const SoftBall *next)
{
    for (s32 i = 0; i < BALL_POINTS; ++i) {
        self->points[i].velocity = subtract(add(next->points[i].position, next->center),
                                            add(self->points[i].position, self->center));
        bitsOf(self->points[i].position) = bitsOf(next->points[i].position);
    }
    u128 center = bitsOf(self->center);
    u128 previous = bitsOf(self->previousCenter);
    bitsOf(self->previousCenter) = center;
    Floats wayBefore = subtract((Floats)center, (Floats)previous);
    u128 moved = withW(bitsOf(next->center), 1.0f);
    s64 wasMoving = isDifferent(center, previous);
    bitsOf(self->center) = moved;
    if (wasMoving) {
        Floats way = subtract((Floats)moved, (Floats)center);
        if (dot(normalized(way), normalized(wayBefore)) < 0.5f)
            ++self->turns;
    }
}

/*
 * For a floor at height 0: lifts each point that is below it and leaves it only the vertical part of its velocity, turned
 * around. Not used; it compares the positions without the center. The greatest depth is found but not used, and the number
 * of points that it returns is always 0.
 */
s32 SoftBall_bounceOffFloor(SoftBall *self)
{
    s32 count = 0;
    f32 deepest = 0.0f;
    for (s32 i = 0; i < BALL_POINTS; ++i) {
        u128 position = bitsOf(self->points[i].position);
        f32 y = getY(position);
        if (y < 0.0f) {
            f32 depth = -y;
            /* matching device: count up and down around the comparison. */
            ++count;
            bool deeper = isLess(deepest, depth);
            --count;
            if (deeper)
                deepest = depth;
            u128 &velocity = bitsOf(self->points[i].velocity);
            bitsOf(self->points[i].position) = withY(position, 0.0f);
            Floats turned = subtract(subtract(vuUnitW, vuUnitW), (Floats)velocity);
            velocity = (u128)turned;
            velocity = withX(velocity, 0.0f);
            velocity = withZ(velocity, 0.0f);
        }
    }
    return count;
}

/*
 * Looks for a wall with a ball around the center on its way since the last frame, and counts the points that are behind that
 * wall. With bounce, each of them changes places with its position in `before`, which SoftBall_follow turns into the
 * opposite velocity. Returns a set of the points behind the wall, one bit for each; the owners compare it with the one of the
 * last frame to see whether the body lies still.
 */
s32 SoftBall_collide(SoftBall *self, SoftBall *before, bool bounce, void *finder, u8 unknown)
{
    s32 behind = 0;
    WallHit hit;
    WallHit unusedHit;      /* matching device: retail has the space for it */
    u128 to = bitsOf(self->center), from = bitsOf(self->previousCenter);
    LineHit_constructThick(&hit, from, to, finder, 0, unknown, self->radius);
    s32 result = 0;
    if (hit.found) {
        Floats normal = hit.normal;
        bitsOf(self->wall) = simd_withW((u128)normal, -dot(normal, hit.point));
        s64 isWall;
        IS_DIFFERENT(isWall, bitsOf(self->wall), makeVector(0.0f, 0.0f, 0.0f, 0.0f), result);
        result = 0;
        if (isWall) {
            for (s32 i = 0; i < BALL_POINTS; ++i) {
                Floats point = add(self->points[i].position, self->center);
                u128 wall = bitsOf(self->wall);
                if (dot((Floats)wall, point) + getW(wall) < 0.0f) {
                    behind |= 1 << i;
                    ++before->contacts;
                    if (bounce) {
                        Floats old = add(before->points[i].position, before->center);
                        self->points[i].position = subtract(old, self->center);
                        before->points[i].position = subtract(point, before->center);
                    }
                }
            }
            result = behind;
        }
    }
    return result;
}

/* Debug drawing. Not used. */
void SoftBall_draw(const SoftBall *self)
{
    drawPoints(self->points, BALL_POINTS);
}

/* A rotation that turns with the body, and its position, without the size. The axes are taken from three corners and are not
 * those of the matrix of SoftBall_place: the owner keeps the difference to the model at the start. */
void SoftBall_getMatrix(const SoftBall *self, NavMatrix *matrix)
{
    Floats corner = *self->axes[0];
    Floats z = normalized(subtract(corner, *self->axes[1]));
    u128 zBits = (u128)z;
    Floats y = normalized(cross(z, subtract(corner, *self->axes[2])));
    Floats center = add(scale(add(self->points[0].position, self->points[11].position), 0.5f), self->center);
    Floats x = cross(y, z);
    matrix->position = (Floats)withW1((u128)center, 1.0f);
    matrix->axis[0] = (Floats)withW1((u128)x, 0.0f);
    matrix->axis[1] = (Floats)withW2((u128)y, 0.0f);
    matrix->axis[2] = (Floats)withW1(zBits, 0.0f);
}

/* The matrix that SoftBall_place would need for the body as it is now: rotation, size and position. */
void SoftBall_getScaledMatrix(const SoftBall *self, NavMatrix *matrix)
{
    Floats top = self->points[0].position;
    Floats bottom = self->points[11].position;
    Floats y = normalized(subtract(top, bottom));
    u128 yBits = (u128)y;
    Floats x = normalized(cross(y, subtract(self->points[1].position, self->points[8].position)));
    Floats center = add(scale(add(top, bottom), 0.5f), self->center);
    Floats z = cross(x, y);
    f32 radius = self->radius;
    matrix->axis[0] = scale((Floats)withW(x, 0.0f), radius);
    matrix->axis[1] = scale((Floats)withW(yBits, 0.0f), radius);
    matrix->axis[2] = scale((Floats)withW(z, 0.0f), radius);
    matrix->position = (Floats)withW(center, 1.0f);
}
}
