/*
 * Walking on the mesh of triangles of a stage: NavWalker, NavMover and NavFlyer hold an enemy inside of the mesh.
 * navigation_walkers.h explains the three and what a wall is.
 */
#include "game/enemies/navigation_walkers.h"
#include "game/enemies/navigation_debug.h"
#include "game/enemies/navigation_math.h"

enum { CORNERS = 3 };

/* How often a way is tried with another end if it runs back into the triangle where it began. */
enum { MOST_TRIES = 100 };

extern "C" {
/* ---- the mesh (class NavGraph) ---- */
u16 NavTriangle_getLinkCount(const NavTriangle *self);                     /* the number of neighbors */
NavTriangle *NavTriangle_getNeighbour(const NavTriangle *self, s32 i);     /* a neighbor */
u16 NavTriangle_getLinkKind(const NavTriangle *self, s32 i);              /* not 0: the way to this neighbor is closed */
s32 NavTriangle_getSharedEdge(const NavTriangle *self, s32 i);              /* the wall that leads to this neighbor, or -1 */
u128 NavTriangle_getCorner(const NavTriangle *self, s32 corner) throw(); /* the place of a corner */
u128 NavTriangle_getCentre(const NavTriangle *self);                    /* the center */
/* Whether a point is above or below the triangle; a bool. margin: also this far outside of it. */
s32 NavTriangle_contains(const NavTriangle *self, u128 point, f32 margin);
/* The end of the way from one point to another: `to`, or the place where the mesh ends. last: gets the triangle there.
 * returned: gets true if the way comes back to the triangle where it began; then last is 0. */
u128 NavTriangle_walk(const NavTriangle *self, u128 from, u128 to, NavTriangle **last, bool *returned);
/* The same; an end at the edge of the mesh is moved by margin toward the center of its triangle. */
u128 NavTriangle_walkInside(const NavTriangle *self, u128 from, u128 to, f32 margin, NavTriangle **last);
/* The end of a way of this length, through open neighbors only; 0 if it does not cross the triangle. */
u128 NavTriangle_followRay(NavTriangle *self, u128 start, u128 direction, f32 length, NavTriangle **last);

f32 Vector_getW(u128 v);                                      /* w */
u128 simd_withW(u128 xyz, f32 w);
Floats randomHorizontalDirection();                                         /* a random direction without height, of length 1 */
void Matrix_construct(NavMatrix *self);                            /* the empty constructor of a matrix */
NavMatrix *Matrix_fromQuaternion(NavMatrix *out, u128 quaternion);
NavMatrix *Matrix_multiply(NavMatrix *out, const NavMatrix *left, const NavMatrix *right);
}

/* point with another height. matching device: withY with its steps in another order. */
static inline u128 withHeight(u128 point, f32 y)
{
    u128 xy = interleave(y, point);
    return m2c_ee_pcpyld(m2c_ee_pcpyud(point, point), xy);
}

/* point with the height of other. */
static inline u128 withHeightOf(u128 point, u128 other) { return withHeight(point, getY(other)); }

/* The distance of a point from a wall: negative if it is behind it. */
static inline f32 distanceFrom(u128 plane, Floats point) { return dot((Floats)plane, point) + Vector_getW(plane); }

/* ---- walls ---- */

/* The next functions work for NavWalls, whose triangle is given, and for NavMover and NavFlyer, which know it themselves. */
static inline NavTriangle *triangleOf(const NavWalls *, NavTriangle *triangle) { return triangle; }
static inline NavTriangle *triangleOf(const NavBody *self, NavTriangle *) { return self->triangle; }

/* The upright plane on the edge from corner i to the next one: through both and a point 10 below the first. */
template <class Walls>
static inline void makeWall(Walls *walls, s32 i, NavTriangle *triangle = 0)
{
    s32 next = (i + 1) % CORNERS;
    /* matching device: plain quadwords; the compiler gives them their places on the stack at the call. */
    u128 start, end, below;
    below = NavTriangle_getCorner(triangleOf(walls, triangle), i);
    below = withY(below, getY(below) - 10.0f);
    start = NavTriangle_getCorner(triangleOf(walls, triangle), i);
    end = NavTriangle_getCorner(triangleOf(walls, triangle), next);
    nav_makePlane(&walls->planes[i], (Vector *)&start, (Vector *)&end, (Vector *)&below);
}

/* Moves a wall inward. */
template <class Walls>
static inline void moveWall(Walls *walls, s32 i, const f32 &distance)
{
    u128 plane = walls->planes[i].quad;
    walls->planes[i].quad = simd_withW(plane, getW(plane) - distance);
}

/* Finds out which wall leads to which neighbor. Closed ones are left out. */
template <class Walls>
static inline void findNeighbors(Walls *walls, NavTriangle *triangle = 0)
{
    for (s32 i = 0; i < NavTriangle_getLinkCount(triangleOf(walls, triangle)); ++i) {
        if (!NavTriangle_getLinkKind(triangleOf(walls, triangle), i)) {
            s32 wall = NavTriangle_getSharedEdge(triangleOf(walls, triangle), i);
            if (wall >= 0)
                walls->neighbors[wall] = i;
        }
    }
}

/* The place where a way ends, for NavMover_limit and NavFlyer_limit. */
static inline __attribute__((always_inline)) Vector limitWay(const NavBody *self, Vector point)
{
    if (!self->triangle)
        return point;
    NavTriangle *last = 0;
    u128 end = NavTriangle_walkInside(self->triangle, self->position, point, 0.001f, &last);
    if (!last)
        return self->position;
    Vector result;
    if (!(NavTriangle_contains(last, end, 0.0f) & 0xFF))
        result = withHeightOf(NavTriangle_getCentre(last), point);
    else
        result = withHeightOf(end, point);
    return result;
}

/* ---- matrices for the debug drawing ---- */

/* A color, or any vector. matching device: x and y are packed first, in makeVector z and w. */
static inline __attribute__((always_inline)) u128 makeColor(f32 red, f32 green, f32 blue, f32 alpha)
{
    u128 xy = m2c_ee_ppacw_bits(green, red);
    u128 zw = m2c_ee_ppacw_bits(alpha, blue);
    return m2c_ee_ppacw(zw, xy);
}

static inline Floats upAxis()
{
    Floats up;
    /* matching device: it begins without a value and is filled one part at a time. */
    asm("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, vuUnitW, vuUnitW, up);
    return __builtin_mips5900_vaddbc(2, vuUnitW, vuUnitW, 8, up);
}

/* matching device: a matrix with a constructor. */
struct DrawMatrix : NavMatrix {
    DrawMatrix() { Matrix_construct(this); }
};

static inline DrawMatrix operator*(const DrawMatrix &left, const DrawMatrix &right)
{
    DrawMatrix result;
    Matrix_multiply(&result, &left, &right);
    return result;
}

static inline DrawMatrix scaleMatrix(u128 factors)
{
    DrawMatrix m;
    Floats v = (Floats)factors;
    Floats x = __builtin_mips5900_vsub(14, v, v, v);
    Floats y = __builtin_mips5900_vsub(13, v, v, v);
    Floats z = __builtin_mips5900_vsub(11, v, v, v);
    m.axis[0].quad = (u128)x;
    m.axis[1].quad = (u128)y;
    m.axis[2].quad = (u128)z;
    m.position.quad = (u128)vuUnitW;
    return DrawMatrix(m);
}

extern "C" {

/* The plane through three points, for walls and for the sides of a box. The corners go around so that the normal, seen from
 * its tip, has them in counterclockwise order. */
void nav_makePlane(Vector *plane, const Vector *a, const Vector *b, const Vector *c)
{
    Floats first = *a;
    Floats second = subtract(*b, first);
    Floats third = subtract(*c, first);
    Floats normal = normalized(cross(second, third));
    *plane = normal;
    *plane = withW(normal, -dot(normal, *a));
}

/* Where two walls meet, seen from above: x and z of the common line, height 0. Parallel walls give the origin. */
Vector nav_intersectWalls(const Vector *first, const Vector *second)
{
    Vector result;
    result = vuUnitW;
    u128 a = *first, b = *second;
    f32 ax = getX(a), bx = getX(b);
    f32 az = getZ(a), bz = getZ(b);
    f32 aw = -getW(a), bw = -getW(b);
    f32 determinant = az * bx - ax * bz;
    if (determinant != 0.0f) {
        result = withX(result, (az * bw - aw * bz) / determinant);
        result = withZ(result, (aw * bx - ax * bw) / determinant);
    }
    return result;
}

/* Debug drawing: a disc of radius `size` on the plane, where the position is nearest to it, a small ball in its middle and
 * a line along the normal, half as long as size. drawMode goes to both switches of the drawing. */
void nav_drawPlane(const Vector *plane, const Vector *position, const Vector &color, u8 drawMode, f32 size)
{
    DbgDraw &draw = debugDraw();
    DbgDraw_setDepthWrite(&draw, drawMode);
    DbgDraw_setDepthTest(&draw, drawMode);

    u128 normal = *plane;
    Floats point = *position;
    Vector center;
    center = subtract(point, scale((Floats)normal, distanceFrom(normal, point)));

    /* The rotation that turns the y axis into the normal, as a quaternion. */
    DrawMatrix matrix;
    Floats up = upAxis();
    Floats direction = *plane;
    Floats axis = cross(up, direction);
    f32 root = __builtin_sqrtf((dot(up, direction) + 1.0f) * 2.0f);
    axis = scale(axis, 1.0f / root);
    Matrix_fromQuaternion(&matrix, simd_withW((u128)axis, root * 0.5f));
    matrix = matrix * scaleMatrix(makeColor(size, 0.0f, size, 1.0f));
    matrix.position = withW(center, 1.0f);
    DbgDraw_addCylinder(&draw, &matrix, color, 0);
    DbgDraw_addMarker(&draw, center, color, 1.0f);
    Vector end;
    end = add(center, scale(scale(*plane, size), 0.5f));
    DbgDraw_addLine(&draw, center, color, end, color);
}

}

/* ---- NavWalker ---- */

/* The compiler makes two copies of it, NavWalker_construct_base and NavWalker_construct. Not used: the objects that have a
 * walker prepare its memory themselves and call NavWalker_start. */
NavWalker::NavWalker(NavTriangle *triangle, const Vector *position, f32 margin)
{
    this->triangle = triangle;
    NavWalker_start(this, triangle, position, margin);
}

extern "C" {

/* Puts the walker onto a triangle. Also called later, when an enemy comes back onto the mesh in another way than by walking,
 * as after a jump. margin: 5 for the default enemies then. The listener is set back to one that agrees to everything. */
void NavWalker_start(NavWalker *self, NavTriangle *triangle, const Vector *position, f32 margin)
{
    u128 place = withY(*position, 0.0f);
    self->triangle = triangle;
    self->position = place;
    self->margin = margin;
    NavWalker_updateWalls(self);
    static NavWalkerListener agrees;
    self->listener = &agrees;
}

/* Whether a point is on the walker's own triangle, up to its real edges. */
s32 NavWalker_isInside(const NavWalker *self, Vector point)
{
    s32 inside = 0;
    if (self->triangle)
        inside = NavTriangle_contains(self->triangle, point, 0.0f) & 0xFF;
    return inside;
}

/* Where a straight way from the walker's position to a point ends: there, or at the edge of the mesh. The walker does not
 * move. For example for the end of a jump. */
Vector NavWalker_limit(const NavWalker *self, Vector point)
{
    NavTriangle *last;
    if (self->triangle)
        return navTriangle_followLine(self->triangle, self->position, point, &last);
    return point;
}

/* Makes the walls of a triangle, moved inward by the margin, and finds the neighbor behind each of them. */
void NavWalker_makeWalls(const NavWalker *self, NavWalls *walls, NavTriangle *triangle)
{
    for (s32 i = 0; i < CORNERS; ++i) {
        makeWall(walls, i, triangle);
        moveWall(walls, i, self->margin);
    }
    walls->neighbors[0] = walls->neighbors[1] = walls->neighbors[2] = -1;
    findNeighbors(walls, triangle);
}

/* Makes the walls of the walker's triangle and of all its neighbors. Called whenever it comes to another triangle. */
void NavWalker_updateWalls(NavWalker *self)
{
    NavWalker_makeWalls(self, &self->walls, self->triangle);
    for (s32 i = 0; i < CORNERS; ++i)
        self->corners[i].quad = nav_intersectWalls(&self->walls.planes[i], &self->walls.planes[(i + 1) % CORNERS]);
    for (s32 i = 0; i < NavTriangle_getLinkCount(self->triangle); ++i)
        NavWalker_makeWalls(self, &self->neighborWalls[i], NavTriangle_getNeighbour(self->triangle, i));
    self->behindWalls = 0;
}

/* Returns the walls that a point is behind and that have no neighbor. passages: gets those with a neighbor, where the
 * triangle may be left. */
s32 NavWalker_testWalls(const NavWalker *self, const Vector *point, const NavWalls *walls, s32 *passages)
{
    *passages = 0;
    s32 behind = 0;
    for (s32 i = 0; i < CORNERS; ++i) {
        if (distanceFrom(walls->planes[i], *point) < 0.0f) {
            if (walls->neighbors[i] >= 0)
                *passages |= 1 << i;
            else
                behind |= 1 << i;
        }
    }
    return behind;
}

/* As NavWalker_testWalls, but a point that reaches into a neighbor is compared with the walls of that one too; then the
 * answer is all three walls. Not used. */
s32 NavWalker_findWalls(const NavWalker *self, const Vector *point)
{
    s32 passages;
    s32 unused;
    s32 behind = NavWalker_testWalls(self, point, &self->walls, &passages);
    if (behind != 0)
        return behind;
    for (s32 i = 0; i < CORNERS; i++) {
        if (passages & 1)
            behind |= NavWalker_testWalls(self, point, &self->neighborWalls[self->walls.neighbors[i]], &unused);
        passages >>= 1;
    }
    return behind ? 7 : 0;
}

/*
 * The enemy has moved to `wanted`. Returns the place where it may stand and puts the walker there; the enemy then takes that
 * place. Called once per frame.
 *
 * The listener is told first if the walls that the place is behind are others than the last time. Within the triangle any
 * place is right, even behind a wall: the margin is only for the listener. Otherwise the way is followed over the triangles.
 * If that leads back into the first one, another end is tried, up to 100 times: in a random direction from the wanted one,
 * half as far as the way is long and 1 % farther each time. If there is no way, the walker stays and only takes the height.
 */
Vector NavWalker_move(NavWalker *self, const Vector *wanted)
{
    if (!self->triangle)
        return *wanted;
    NavTriangle *last;
    s32 passages;
    Vector place = *wanted;
    Vector *placeAddress = &place;      /* matching device: the address stays in a register */
    s32 walls = NavWalker_testWalls(self, placeAddress, &self->walls, &passages);
    if (walls != self->behindWalls) {
        self->listener->onWalls(self, placeAddress, placeAddress, walls);
        self->behindWalls = walls;
    }
    if ((u8)NavTriangle_contains(self->triangle, place, 0.0f))
        return self->position = place;
    last = 0;
    u128 center = place;
    Floats way = subtract((Floats)center, self->position);
    way = (Floats)withY((u128)way, 0.0f);
    f32 radius = length(way) * 0.5f;
    for (s32 i = 0; i < MOST_TRIES; ++i) {
        last = 0;
        bool returned = false;
        place = NavTriangle_walk(self->triangle, self->position, place, &last, &returned);
        if (!returned)
            break;
        Floats direction = randomHorizontalDirection();
        Floats offset = scale(direction, radius);
        radius *= 1.01f;
        place = add((Floats)center, offset);
    }
    if (!last || !(u8)NavTriangle_contains(last, place, 0.0f)) {
        self->listener->onWalls(self, placeAddress, placeAddress, walls);
        return self->position = withHeightOf(self->position, *wanted);
    }
    place = withHeightOf(place, *wanted);
    self->position = place;
    self->triangle = last;
    NavWalker_updateWalls(self);
    return place;
}

/*
 * A simpler form of NavWalker_move that leaves more to the listener. Not used.
 * The end of the way, which is 0.01 inside of the mesh if the mesh ends before, normally lies on its last triangle: then the
 * walker changes to that one, and onCross decides whether it also takes the new place (with its old height). Otherwise it
 * takes the place unless onCross answers that it is done.
 */
void NavWalker_moveStraight(NavWalker *self, const Vector *wanted)
{
    if (!self->triangle)
        return;

    /* matching device: one struct for the order on the stack. */
    struct {
        Vector place;
        s32 passages;
        NavTriangle *last;
        u128 end;
    } way;

    way.place = *wanted;
    s32 walls = NavWalker_testWalls(self, &way.place, &self->walls, &way.passages);
    if (walls != self->behindWalls) {
        self->listener->onWalls(self, wanted, &way.place, walls);
        self->behindWalls = walls;
    }

    if ((u8)NavTriangle_contains(self->triangle, way.place, 0.0f)) {
        self->position = way.place;
        return;
    }

    way.end = NavTriangle_walkInside(self->triangle, self->position, way.place, 0.01f, &way.last);
    if (!(u8)NavTriangle_contains(way.last, way.end, 0.0f)) {
        if (!self->listener->onCross(self, (Vector *)&way.end, &self->position, 1))
            self->position = way.end;
    } else {
        self->triangle = way.last;
        if (self->listener->onCross(self, wanted, (Vector *)&way.end, 1))
            self->position = withHeightOf(way.end, self->position);
        NavWalker_updateWalls(self);
    }
}

/* Debug drawing: the three walls near the walker in red, a green line of 10 at each corner between two walls, and the edges
 * of the triangle, red where the mesh ends and black where it goes on. */
void NavWalker_draw(const NavWalker *self)
{
    if (self->triangle == 0)
        return;
    for (s32 i = 0; i < CORNERS; i++) {
        Vector red;
        red = makeColor(1.0f, 0.0f, 0.0f, 1.0f);
        nav_drawPlane(&self->walls.planes[i], &self->position, red, 1, 10.0f);
    }
    DbgDraw &draw = debugDraw();
    DbgDraw_setDepthWrite(&draw, 1);
    DbgDraw_setDepthTest(&draw, 1);
    for (s32 i = 0; i < CORNERS;) {
        f32 one = 1.0f;
        f32 zero = 0.0f;
        s32 next = i + 1;
        s32 j = next % CORNERS;
        u128 corner = self->corners[i].quad;
        corner = withHeightOf(corner, NavTriangle_getCorner(self->triangle, j));
        u128 green = makeColor(zero, one, zero, one);
        Floats up = (Floats)makeColor(zero, 10.0f, zero, zero);
        Floats top = add((Floats)corner, up);
        DbgDraw_addLine(&draw, corner, green, (u128)top, green);

        /* The edge, 1 above the ground. */
        u128 start = NavTriangle_getCorner(self->triangle, i);
        start = withY(start, getY(start) + one);
        u128 end = NavTriangle_getCorner(self->triangle, j);
        end = withY(end, getY(end) + one);
        u128 color;
        if (self->walls.neighbors[i] < 0)
            color = makeColor(one, zero, zero, one);
        else
            color = makeColor(zero, zero, zero, one);
        DbgDraw_addLine(&draw, start, color, end, color);
        i = next;
    }
}

/* ---- NavMover ---- */

/* Puts the mover onto a triangle: when an enemy begins. */
void NavMover_start(NavMover *self, NavTriangle *triangle, const Vector *position)
{
    self->triangle = triangle;
    self->position = *position;
    NavMover_updateWalls(self);
}

/* Makes the walls of the mover's triangle, moved inward by 1. Called whenever it comes to another triangle. */
void NavMover_updateWalls(NavMover *self)
{
    for (s32 i = 0; i < CORNERS; ++i) {
        makeWall(self, i);
        moveWall(self, i, 1.0f);
    }
    self->neighbors[2] = self->neighbors[1] = self->neighbors[0] = -1;
    findNeighbors(self);
    self->blocked = false;
}

/*
 * The enemy has moved to `wanted`. Returns the place where it may stand; with commit it also puts the mover there. Called
 * once per frame.
 *
 * First the listener is told if the place is behind a wall without a neighbor, once for each time; of several walls it gets
 * the one that the place is farthest behind. Then the way is followed as in NavWalker_move. If there is no way, the mover
 * stays where it was, also in its height.
 */
Vector NavMover_move(NavMover *self, const Vector *wanted, bool commit)
{
    if (!self->triangle)
        return *wanted;
    f32 farthest = 0.0f;
    s32 wall = -1;
    for (s32 i = 0; i < CORNERS; ++i) {
        if (self->neighbors[i] < 0) {
            f32 distance = distanceFrom(self->planes[i], *wanted);
            if (distance < farthest) {
                farthest = distance;
                wall = i;
            }
        }
    }
    if (wall < 0) {
        self->blocked = false;
    } else {
        if (!self->blocked) {
            if (self->listener)
                self->listener->onBlocked(self, wanted, wall);
            self->blocked = true;
        }
    }

    u128 end = withY(*wanted, 0.0f);
    Vector place;
    place = end;
    if (NavTriangle_contains(self->triangle, end, 0.0f) & 0xFF) {
        self->position = *wanted;
        return *wanted;
    }
    Floats way = subtract((Floats)end, self->position);
    way = (Floats)withY((u128)way, 0.0f);
    f32 radius = length(way) * 0.5f;
    NavTriangle *last = 0;
    for (s32 i = 0; i < MOST_TRIES; ++i) {
        last = 0;
        bool returned = false;
        place = NavTriangle_walk(self->triangle, withHeight(self->position.quad, 0.0f), place, &last, &returned);
        if (!returned)
            break;
        Floats step = scale(randomHorizontalDirection(), radius);
        radius *= 1.01f;
        place = add((Floats)end, step);
    }
    if (!last || !(u8)NavTriangle_contains(last, place, 0.0f))
        return self->position;
    place = withHeightOf(place, *wanted);
    if (commit) {
        self->position = place;
        self->triangle = last;
        NavMover_updateWalls(self);
    }
    return place;
}

/* Where a straight way from the mover's position to a point ends, with the height of the point: there, or just before the
 * edge of the mesh. The mover does not move. If the end is not on a triangle, the center of the last one is the answer. */
Vector NavMover_limit(const NavMover *self, Vector point)
{
    return limitWay(self, point);
}

/* Debug drawing, as NavWalker_draw without the corners. */
void NavMover_draw(const NavMover *self)
{
    if (self->triangle == 0)
        return;
    for (s32 i = 0; i < CORNERS; i++) {
        Vector red;
        red = makeColor(1.0f, 0.0f, 0.0f, 1.0f);
        nav_drawPlane(&self->planes[i], &self->position, red, 1, 10.0f);
    }
    DbgDraw &draw = debugDraw();
    DbgDraw_setDepthWrite(&draw, 1);
    DbgDraw_setDepthTest(&draw, 1);
    for (s32 i = 0; i < CORNERS;) {
        f32 one = 1.0f;
        f32 zero = 0.0f;
        /* matching device: z and w of the colors are packed before the two calls. */
        register u128 zw asm("t7");
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(one), "r"(zero));
        u128 blueAlpha = zw;
        s32 next = i + 1;
        u128 start = NavTriangle_getCorner(self->triangle, i);
        start = withY(start, getY(start) + one);
        u128 end = NavTriangle_getCorner(self->triangle, next % CORNERS);
        end = withY(end, getY(end) + one);
        u128 color;
        if (self->neighbors[i] < 0)
            color = m2c_ee_ppacw(blueAlpha, m2c_ee_ppacw_bits(zero, one));
        else
            color = m2c_ee_ppacw(blueAlpha, m2c_ee_ppacw_bits(zero, zero));
        DbgDraw_addLine(&draw, start, color, end, color);
        i = next;
    }
}

/* ---- NavFlyer ---- */

/* Puts the flyer onto a triangle: when an enemy begins. */
void NavFlyer_start(NavFlyer *self, NavTriangle *triangle, const Vector *position)
{
    self->triangle = triangle;
    self->position = *position;
    NavFlyer_updateWalls(self);
}

/* Makes the walls of the flyer's triangle, exactly on its edges. */
void NavFlyer_updateWalls(NavFlyer *self)
{
    for (s32 i = 0; i < CORNERS; ++i)
        makeWall(self, i);
    self->neighbors[2] = self->neighbors[1] = self->neighbors[0] = -1;
    findNeighbors(self);
    self->blocked = false;
}

/*
 * The enemy has moved to `wanted`. Returns the place where it may be and puts the flyer there. Called once per frame. If the
 * way ends at the edge of the mesh, the flyer stays and the listener is told, in each frame.
 *
 * When the flyer comes to another triangle, its walls are not made anew (NavMover_move does that): from then on the listener
 * gets walls of the triangle where it started. Probably a mistake.
 */
Vector NavFlyer_move(NavFlyer *self, const Vector *wanted)
{
    if (!self->triangle)
        return *wanted;
    if ((u8)NavTriangle_contains(self->triangle, *wanted, 0.0f)) {
        self->position = *wanted;
        return *wanted;
    }
    NavTriangle *last = 0;
    Vector place;
    place = NavTriangle_walk(self->triangle, self->position, *wanted, &last, 0);
    if (!last || last == self->triangle || !(u8)NavTriangle_contains(last, place, 0.0f)) {
        s32 count = 0;
        s32 wall = 0;
        for (s32 i = 0; i < CORNERS; ++i) {
            if (distanceFrom(self->planes[i], *wanted) < 0.0f) {
                ++count;
                wall = 1 << i;
            }
        }
        if (self->listener)
            self->listener->onBlocked(self, wanted, count, wall);
        self->blocked = true;
        return self->position;
    }
    self->position = place;
    self->triangle = last;
    return place;
}

/* As NavMover_limit. Not used. */
Vector NavFlyer_limit(const NavFlyer *self, Vector point)
{
    return limitWay(self, point);
}

/* ---- functions of the headers ---- */

/*
 * Follows a straight way over the triangles, through open neighbors only. Returns `end`, or the place where the mesh ends;
 * the start if the way does not even cross this triangle. last: gets the triangle that was reached, may be 0. An inline
 * function of the original: many files use this one copy.
 */
Vector navTriangle_followLine(NavTriangle *self, Vector start, Vector end, NavTriangle **last)
{
    struct { Vector result, start; } pair;
    Floats way = subtract(end, start);
    pair.start = start;
    f32 distance = length(way);
    if (last)
        *last = 0;
    Floats direction = scale(way, 1.0f / distance);
    pair.result = NavTriangle_followRay(self, start, (u128)direction, distance, last);
    /* matching device: the address of the start is formed before the comparison. */
    register Vector *answer asm("t6") = &pair.start;
    asm("" : "+r"(answer));
    answer = m2c_ee_ne128(pair.result, 0) ? &pair.result : answer;
    return *answer;
}
}

/* The default listener agrees to everything. */
s32 NavWalkerListener::onWalls(NavWalker *, const Vector *, Vector *, s32)
{
    return 1;
}

s32 NavWalkerListener::onCross(NavWalker *, const Vector *, Vector *, s32)
{
    return 1;
}
