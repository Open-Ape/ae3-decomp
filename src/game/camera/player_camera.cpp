/*
 * The camera of the mini game "Mesal Gear Solid": how its views follow the player, and the camera that goes from view to view.
 * include/game/camera/player_camera.h says which views there are and who starts them.
 *
 * The update of the player (MGSPlayerEntity_endUpdate) calls the functions mgsPlayer_update... in every frame, each with the name of the
 * view it moves. Directions: the stages are looked at along the z axis, so NormalCamera stands on the side of -z.
 */
#include "game/camera/player_camera.h"
#include "game/camera/turns.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

extern "C" {
/* names of points of the player's model and of views; every use has its own copy */
extern const simd::Octaword D_006F8E90, D_006F8EB0;     /* "mark_ref": the head */
extern const simd::Octaword D_006F8ED0, D_006F8EF0;     /* "mark_ref" */
extern const simd::Octaword D_006F8FA0, D_006F8FC0;     /* "PreIntrudeCamera" */
extern const simd::Octaword D_006F8FE0;                 /* "mark_ref" */
extern const simd::Octaword D_006F9050, D_006F9070;     /* "LuaCamera" */
extern const simd::Octaword D_006F9090, D_006F90B0;     /* "LuaCamera" */
extern const simd::Octaword D_006F9010;                 /* "mark_ref" */
extern const char D_006F90F8[];                         /* "NormalCamera" */
extern const u128 D_006F90D0, D_006F90E0;               /* (0, 0, 0, 0) */

void MGSCameraZone_getView(const MGSCameraZone *self, Vec position, Vec *eye, Vec *lookAt, bool halfway);
extern const void *MGSCamera_vtable[];
extern u8 D_00635548;                                   /* the game stands still */
extern u8 gameRandom;                                   /* the random numbers that everything uses */
f32 Random_float(void *random, f32 low, f32 high);     /* a random number between two others */
simd::Octaword Octaword_fromText(const char *text);

void *_Znwj(u32);
void _ZdlPv(void *);
int strcmp(const char *, const char *);

/* The matrix of a point of the player's own model, */
s32 Puppet_getMarkMatrixByName(MGSPlayerView *self, const simd::Octaword &point, Matrix *out);
/* and of a point of another model, which first gives the object that knows its points. */
void *Model_getMarks(void *model);
s32 LocatorSet_getMatrixByName(void *points, const simd::Octaword &point, Matrix *out);
struct LaterFaces;
void NearWalls_construct(LaterFaces *self, Vec center, void *ignore, s32 user, s32 twoSided, f32 radius);
/* The corners of the wall that faces this way among the triangles found: upper and lower one of the one end, then of the other,
 * moved into the plane through the point. */
struct WallCorners;
void NearWalls_getFacingQuad(WallCorners *out, const WallContacts *faces, u128 normal, u128 point);
}

/* A vector of four numbers in memory of its own, for a function that takes a reference. */
struct MadeVector : simd::Vector {
    MadeVector(u128 v) { quad = v; }
    MadeVector(f32 x, f32 y, f32 z, f32 w) { quad = makeVec(x, y, z, w); }
};

/* ---- Walls ---- */

struct WallCorner {
    simd::Vector position;
    WallCorner() {}
};
struct WallCorners {
    WallCorner corner[4];       /* upper and lower one of the one end, then of the other */
};

/* The triangles around a point. */
struct WallFaces {
    WallContacts found;

    WallFaces(u128 center, f32 radius) : found(center, 0, 4, 0, radius) {}
    ~WallFaces() { delete[] found.entries; }
};

/* A point 0.1 in front of a wall. */
static inline Vec inFront(Vec point, Vec normal) { return add(point, scale(normal, 0.1f)); }

static inline f32 distance(const WallCorner &a, const WallCorner &b)
{
    Vec d = subtract(a.position, b.position);
    return __builtin_sqrtf(Vector_dot(d, d));
}

/* Does this wall stop the camera? Not if it is less than 5 wide: the camera looks past a pillar. */
extern "C" s32 mgsCamera_isWideWall(u128 point, u128 normal)
{
    WallCorners corners;
    WallFaces faces(bits(inFront((Vec)point, (Vec)normal)), 1.0f);
    NearWalls_getFacingQuad(&corners, &faces.found, normal, bits(inFront((Vec)point, (Vec)normal)));
    f32 width = distance(corners.corner[0], corners.corner[2]);
    if (width < 5.0f)
        return 0;
    return 1;
}

/* The same for BehindCamera, which stays in front of very thin things (up to 3) too. */
extern "C" s32 mgsCamera_isWideOrThinWall(u128 point, u128 normal)
{
    WallCorners corners;
    WallFaces faces(bits(inFront((Vec)point, (Vec)normal)), 1.0f);
    NearWalls_getFacingQuad(&corners, &faces.found, normal, bits(inFront((Vec)point, (Vec)normal)));
    f32 width = distance(corners.corner[0], corners.corner[2]);
    if (width > 3.0f && width < 5.0f)
        return 0;
    return 1;
}

/*
 * The first wall on the way of the camera from one point to another: a WallHit without a radius (stage_walls.h).
 * matching device: the points are handed over as vectors, not as integers; that decides about the order of what follows.
 */
struct WallBetween;
extern "C" void constructWallHit(WallBetween *, Vec, Vec, f32 radius, void *ignored, s32 user, u8 twoSided)
    asm("LineHit_constructAnyRadius");
/* The same function, for places where the object is loaded before the radius. */
extern "C" void constructWallHitLate(WallBetween *, Vec, Vec, void *ignored, f32 radius, s32 user, u8 twoSided)
    asm("LineHit_constructAnyRadius");
struct WallBetween {
    simd::Vector point, normal;
    void *object;
    s32 shape, attribute;
    bool found;

    WallBetween() {}
    WallBetween(Vec from, Vec to, void *ignored) { search(from, to, ignored); }
    void search(Vec from, Vec to, void *ignored) { constructWallHit(this, from, to, 0.0f, ignored, 4, false); }
};

/* From a point so far in a direction. */
static inline Vec along(Vec from, Vec direction, f32 distance) { return add(from, scale(normalized(direction), distance)); }

/* The eye goes half a unit in front of the wall. */
static inline void moveInFront(MGSCameraPose *view, const WallBetween &wall)
{
    Vec forward = subtract(view->lookAt, view->eye);
    view->eye = along((Vec)withW(wall.point, 1.0f), forward, 0.5f);
}

/*
 * Looks for walls between the eye and a point 2 units before lookAt, once from each end, and moves the eye in front of a wide
 * one. True if it was moved.
 */
extern "C" s32 mgsCamera_keepOutOfWalls(MGSCameraPose *view, void *ignored)
{
    s32 moved = false;
    Vec eye = view->eye;
    Vec lookAt = view->lookAt;
    Vec before = along(lookAt, subtract(eye, lookAt), 2.0f);
    WallBetween fromTarget(before, eye, ignored);
    if (fromTarget.found) {
        u128 point = withW(fromTarget.point, 1.0f);
        u128 normal = withW(fromTarget.normal, 0.0f);
        if (mgsCamera_isWideWall(point, normal)) {
            moveInFront(view, fromTarget);
            moved = true;
        }
    }
    WallBetween fromEye(view->eye, before, ignored);
    if (fromEye.found) {
        u128 point = withW(fromEye.point, 1.0f);
        u128 normal = withW(fromEye.normal, 0.0f);
        if (mgsCamera_isWideWall(point, normal)) {
            moveInFront(view, fromEye);
            moved = true;
        }
    }
    return moved;
}

/* The same for BehindCamera, first from the side of the eye. */
extern "C" s32 mgsCamera_keepOutOfWallsBehind(MGSCameraPose *view, void *ignored)
{
    s32 moved = false;
    Vec eye = view->eye;
    Vec lookAt = view->lookAt;
    Vec before = along(lookAt, subtract(eye, lookAt), 2.0f);
    WallBetween fromEye(eye, before, ignored);
    if (fromEye.found) {
        u128 point = withW(fromEye.point, 1.0f);
        u128 normal = withW(fromEye.normal, 0.0f);
        if (mgsCamera_isWideOrThinWall(point, normal)) {
            moveInFront(view, fromEye);
            moved = true;
        }
    }
    WallBetween fromTarget(before, view->eye, ignored);
    if (fromTarget.found) {
        u128 point = withW(fromTarget.point, 1.0f);
        u128 normal = withW(fromTarget.normal, 0.0f);
        if (mgsCamera_isWideOrThinWall(point, normal)) {
            moveInFront(view, fromTarget);
            moved = true;
        }
    }
    return moved;
}

/*
 * The vector with another w, y or z. matching device: as withW() and withY() of vectors.h, but from vector to vector, with the
 * steps in between as integers.
 */
static inline Vec vectorWithW(Vec v, f32 w)
{
    s128 high = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}
static inline Vec withHeight(Vec v, f32 y)
{
    s128 low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), low);
}
static inline Vec withZ(Vec v, f32 z)
{
    s128 high = m2c_ee_pcpyud((s128)v, (s128)v);
    s128 pair;
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(z), "r"(high));
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(pair), (s128)v);
}

/* The first step of another x: it goes beside y; turned by one word, they are the lower half of the new vector. */
static inline s128 xBesideX(Vec v, f32 x)
{
    s128 low;
    /* matching device: words without a conversion. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(x), "r"(v));
    return low;
}

static inline bool isBehind(Vec a, Vec b) { return getZ(a) > getZ(b); }

/* The camera always looks towards +z: if the eye has gone past the point it looks at, that point goes to 1 before the eye. */
static inline void keepInFront(MGSCameraPose *view)
{
    Vec eye = view->eye;
    Vec lookAt = view->lookAt;
    if (isBehind(eye, lookAt))
        view->lookAt = withZ(lookAt, getZ(eye) + 1.0f);
}

/* A WallFaces that is made and freed several times. */
struct LaterFaces {
    FoundTriangle *entries;
    s32 count, unused[2];

    void search(Vec center, f32 radius) { NearWalls_construct(this, center, 0, 4, 0, radius); }
    void free() { delete[] entries; }
};

extern "C" void findCorners(WallCorners *out, const LaterFaces *faces, Vec normal, Vec point) asm("NearWalls_getFacingQuad");

/* The upper corners of the wall that a line has found, seen from one unit in front of it: how far do they lie apart? Leaves the
 * upper end in corner[0]; the caller frees the faces. */
static inline f32 edgeWidth(WallCorners &edge, LaterFaces &faces, const WallBetween *wall, f32 radius)
{
    edge.corner[0].position = add(wall->point, wall->normal);
    edge.corner[0].position = vectorWithW(edge.corner[0].position, 1.0f);
    faces.search(edge.corner[0].position, radius);
    findCorners(&edge, &faces, wall->normal, edge.corner[0].position);
    return distance(edge.corner[0], edge.corner[2]);
}

/* matching device: normalized() of vectors.h in two parts, for a function that uses the first one alone. */
static inline f32 inverseLength(Vec v)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, dotVec(v, v), 1));
}
static inline Vec unit(Vec v) { return scale(v, inverseLength(v)); }

/* matching device: the end of the way is calculated in vf2. */
static inline Vec addStep(Vec from, Vec step)
{
    register Vec to asm("vf2") = __builtin_mips5900_vadd(15, from, step, step);
    asm("" : "+j"(to));
    return to;
}

/*
 * Every frame: NormalCamera. It stands on the side of -z, 60 units away from a point 10 above the player and somewhat higher
 * than that, and looks to this point.
 *
 * If a wall at least 5 wide is in the way (or beside the way, 8 to the left or right of it), the camera rises until it looks
 * over the upper edge of the wall, 5 units above it. After 17 walls it gives up. Then mgsCamera_keepOutOfWalls brings it in
 * front of what is still in the way; without such a wall the view goes there slowly, a tenth of the height and a fifth of z in
 * each frame, while x follows at once.
 */
extern "C" void mgsPlayer_placeNormalCamera(MGSCameraPose *view, MGSPlayerView *self)
{
    /* matching device: view is saved before the direction is made. */
    asm("" : "+r"(view));
    u128 slope = m2c_ee_vec4_bits(0.0f, 1.2f, -3.0f, 0.0f);
    s32 attempts = 0;
    WallCorners edge;
    WallBetween straight, side, beside;
    LaterFaces faces;
    MGSCameraView tried;

    Vec v = (Vec)slope;
    f32 inverse = inverseLength(v);

    Vec position = self->position;
    /* matching device: (0, 10, 0, 0), made with one zero word; the position is loaded between the two halves of the
     * calculation of the direction, and the sum is made in vf1. */
    register f32 zero asm("t7") = 0.0f;
    u128 high = packPair(zero, zero);
    asm("" : "+r"(high) : "j"(position));
    u128 low = packPair(zero, 10.0f);
    Vec raised = (Vec)__builtin_mips5900_ppacw((VecWords)high, (VecWords)low);
    Vec direction = scale(v, inverse);
    register Vec first asm("vf1");
    asm("vadd.xyzw %0,%1,%2" : "=j"(first) : "j"(position), "j"(raised));
    Vec lookAt = first;
    Vec eye = addStep(first, scale(direction, 60.0f));

    for (;;) {
        WallBetween *wall = 0;
        WallBetween *query = &straight;
        /* matching device: the radius 0 is loaded before the object. */
        register f32 radius asm("$f12") = 0.0f;
        constructWallHitLate(query, lookAt, eye, self->ignoredObject, radius, 4, false);
        if (!straight.found) {
            f32 x = 8.0f;
            for (s32 i = 0; i < 2; ++i) {
                Vec shift = (Vec)m2c_ee_vec4_bits(x, 0, 0, 0);
                constructWallHitLate(&side, lookAt, add(lookAt, shift), self->ignoredObject, 0.0f, 4, false);
                /* matching device: the way beside the straight one, with its ends in vf2 and vf1. */
                register Vec from asm("vf2") = add(lookAt, shift);
                register Vec to asm("vf1") = add(eye, shift);
                asm("" : "+j"(from) : "j"(to));
                if (side.found) {
                    x -= 16.0f;
                    continue;
                }
                constructWallHitLate(&beside, from, to, self->ignoredObject, 0.0f, 4, false);
                if (beside.found) {
                    if (edgeWidth(edge, faces, &beside, 2.0f) > 5.0f) {
                        wall = &beside;
                        faces.free();
                        break;
                    }
                    faces.free();
                }
                x -= 16.0f;
            }
        } else {
            wall = query;
        }
        if (!wall)
            break;
        if (edgeWidth(edge, faces, wall, 10.0f) < 5.0f) {
            faces.free();
            break;
        }
        Vec over = (Vec)m2c_ee_vec4_bits(getX(self->position.quad), getY(edge.corner[0].position.quad) + 5.0f,
                                         getZ(wall->point.quad), 1.0f);
        eye = addStep(lookAt, scale(unit(subtract(over, lookAt)), 60.0f));
        if (++attempts >= 17) {
            faces.free();
            break;
        }
        faces.free();
    }

    MGSCameraPose_construct(&tried);
    tried.eye = eye;
    tried.lookAt = lookAt;
    if (mgsCamera_keepOutOfWalls(&tried, self->ignoredObject)) {
        Vec triedLookAt = tried.lookAt;
        Vec triedEye = tried.eye;
        view->lookAt = triedLookAt;
        view->eye = triedEye;
    } else {
        view->lookAt = lookAt;
        /* matching device: the register of the present values. */
        register Vec before asm("t6") = view->eye;
        f32 y = getY(before);
        f32 z = getZ(before);
        eye = withHeight(eye, (getY(eye) - y) * 0.1f + y);
        view->eye = withZ(eye, (getZ(eye) - z) * 0.2f + z);
    }
    /* matching device: both vectors are read again. */
    asm("" ::: "memory");
    keepInFront(view);
}

/* Every frame: NormalCamera. */
extern "C" void mgsPlayer_updateNormalCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    mgsPlayer_placeNormalCamera(mgsCamera_findView(name), self);
}

/* matching device: a copy of a name whose stores may touch everything (the union with a char), so that the model of the next
 * function is read before them. */
struct NameForPoint {
    union Half {
        u128 bits;
        char first;
    };
    union {
        Half half[2];
        simd::Octaword name;
    };
    NameForPoint(const simd::Octaword &from)
    {
        half[0].bits = from.lo;
        half[1].bits = from.hi;
    }
};

/* The view from the player's eyes begins or ends: he looks straight ahead again. */
extern "C" void mgsPlayer_resetViewCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    Matrix head;
    if (self->flags & MGS_PLAYER_IN_BOX) {
        NameForPoint point(D_006F8E90);
        LocatorSet_getMatrixByName(Model_getMarks(self->boxModel), point.name, &head);
    } else {
        simd::Octaword point = D_006F8EB0;
        Puppet_getMarkMatrixByName(self, point, &head);
    }
    view->angles = makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    view->startPosition = head.row[3];
    view->lookAt = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
    view->eye = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
}

/* transform() of geometry.h, with the unfinished sum in the register of the vector (turnFrom), and upAxis() with a register
 * of its own (freshUpAxis). matching device: only the registers differ. */
static inline Vec asVec(u128 v) { return (Vec)v; }
static inline Vec turnFrom(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, asVec(m.row[0]), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, asVec(m.row[1]), v, 2, v);
    r = __builtin_mips5900_vmaddbc(15, r, asVec(m.row[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, r, asVec(m.row[3]), v, 8, v);
}
static inline Vec freshUpAxis()
{
    Vec v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, vecUnit, vecUnit, v);
    return __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, v);
}

/* x of the result of a calculation. */
static inline f32 firstLane(Vec v)
{
    f32 x;
    /* matching device: the low word goes to the floating-point unit without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* A direction at right angles to two others; w is 0. */
static inline Vec crossDirection(Vec a, Vec b)
{
    return __builtin_mips5900_vmulbc(8, vecUnit, vecUnit, 1, cross(a, b));
}

/*
 * Every frame in which it is active, one at the beginning and one at the end of the view from the player's eyes: PreViewCamera,
 * from which the camera glides to the next view. At the beginning it stands 40 units behind his head, at the end 10 units from
 * him on the side of NormalCamera.
 */
extern "C" void mgsPlayer_updatePreViewCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    if (!view->active)
        return;
    if (self->flags & MGS_PLAYER_LOOKS) {
        Matrix head;
        simd::Octaword point;
        Vec direction;
        if (self->flags & MGS_PLAYER_IN_BOX) {
            point = D_006F8ED0;
            LocatorSet_getMatrixByName(Model_getMarks(self->boxModel), point, &head);
            direction = head.row[2];
        } else {
            point = D_006F8EF0;
            Puppet_getMarkMatrixByName(self, point, &head);
            Vec up, again;
            /* matching device: the axis (0, 1, 0) is made twice, in two registers. */
            asm("" : "=j"(up), "=j"(again));
            up = __builtin_mips5900_vsub(13, vecUnit, vecUnit, up);
            up = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, up);
            again = __builtin_mips5900_vsub(13, vecUnit, vecUnit, again);
            again = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, again);
            direction = normalized(crossDirection(again, crossDirection(self->direction, up)));
        }

        f32 height = getY(head.row[3].quad);
        Vec from = (Vec)withY(self->position.quad, height + 1.0f);
        Vec lookAt = add(from, head.row[2]);
        if (self->flags & MGS_PLAYER_HANGS) {
            Vec forward = scale(head.row[2], 2.0f);
            from = (Vec)withY(self->position.quad, height + 4.2f);
            lookAt = subtract(from, forward);
        }
        view->lookAt = lookAt;
        view->eye = subtract(lookAt, scale(direction, 40.0f));
    } else {
        Vec direction = normalized((Vec)makeVec(0.0f, 1.2f, -3.0f, 0.0f));
        Vec raised = (Vec)makeVec(0.0f, 10.0f, 0.0f, 0.0f);
        Vec lookAt = __builtin_mips5900_vadd(15, self->position, raised, raised);
        view->lookAt = lookAt;
        view->eye = add(lookAt, scale(direction, 10.0f));
    }
    mgsCamera_keepOutOfWalls(view, 0);
}

/* matching device: vectors by reference, which keep the compiler from ending the next function with a jump. */
static inline MadeVector operator+(const simd::Vector &a, const simd::Vector &b)
{
    Vec sum;
    sum = __builtin_mips5900_vadd(15, (Vec)a.quad, (Vec)b.quad, sum);
    return MadeVector((u128)sum);
}
static inline MadeVector operator*(const simd::Vector &a, f32 factor)
{
    Vec product;
    product = __builtin_mips5900_vmulf(15, (Vec)a.quad, factor, product);
    return MadeVector((u128)product);
}

/*
 * When the player crawls into a hole: PreIntrudeCamera looks at him from 40 units behind and 10 above, for one frame. If he
 * crawls backwards, 20 behind and 2 above for 8 frames.
 */
extern "C" void mgsPlayer_placePreIntrudeCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    view->framesLeft = 1;
    f32 distance = -40.0f;
    if (self->flags & MGS_PLAYER_CRAWLS_BACK) {
        distance = -20.0f;
        view->framesLeft = 8;
        view->eye = self->position + self->direction * distance + MadeVector(0.0f, 2.0f, 0.0f, 0.0f);
    } else {
        view->eye = self->position + self->direction * distance + MadeVector(0.0f, 10.0f, 0.0f, 0.0f);
    }
    view->lookAt = self->position;
    mgsCamera_keepOutOfWalls(view, 0);
}

/* Every frame in a hole: when the frames of PreIntrudeCamera are over, the camera goes on to IntrudeCamera. */
extern "C" void mgsPlayer_updatePreIntrudeCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    if (--view->framesLeft >= 0)
        return;
    if (view->isIdle())
        return;
    if (self->flags & MGS_PLAYER_CRAWLS_BACK) {
        simd::Octaword ended = D_006F8FA0;
        mgsCamera_endView(&ended, MGS_CAMERA_FOLLOW);
    } else {
        simd::Octaword ended = D_006F8FC0;
        mgsCamera_endView(&ended, MGS_CAMERA_SLOW);
    }
}

/* Every frame in a hole: IntrudeCamera looks from one unit above the player's head 20 units ahead, level with the ground. */
extern "C" void mgsPlayer_updateIntrudeCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    Matrix head;
    simd::Octaword point = D_006F8FE0;
    Puppet_getMarkMatrixByName(self, point, &head);
    Vec eye = add((Vec)withY(self->position.quad, getY(head.row[3].quad) + 1.0f), head.row[2]);
    view->eye = eye;
    /* matching device: the axis (0, 1, 0) is made twice, in two registers. */
    Vec again, up;
    up = __builtin_mips5900_vsub(13, vecUnit, vecUnit, up);
    up = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, up);
    again = __builtin_mips5900_vsub(13, vecUnit, vecUnit, again);
    again = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, again);
    Vec ahead = normalized(crossDirection(again, crossDirection(self->direction, up)));
    view->lookAt = add(eye, scale(ahead, 20.0f));
}

/* When the player comes to a wall or lets himself hang from an edge: BehindCamera begins without values. */
extern "C" void mgsPlayer_clearCamera(MGSPlayerView *, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    view->angles = makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    view->lookAt = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
    view->eye = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
    view->startPosition = makeVec(0.0f, 0.0f, 0.0f, 0.0f);
}

/* Moves a view to the side, by a vector. */
static inline void moveBy(MGSCameraPose *view, Vec offset)
{
    view->lookAt = add(view->lookAt, offset);
    view->eye = add(view->eye, offset);
}

/* identity() of geometry.h, written in place. */
static inline void setIdentity(Matrix &m)
{
    VecPairs zero = (VecPairs)(u128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    m.row[3] = (u128)w;
    m.row[1] = (u128)y;
    m.row[0] = (u128)x;
    m.row[2] = (u128)__builtin_mips5900_prot3w(x);
}

/* matching device: a number without its sign, as one instruction. */
static inline f32 withoutSign(f32 x) { asm("abs.s %0,%1" : "=f"(x) : "f"(x)); return x; }

/*
 * Every frame while the player stands with his back at a wall or hangs from an edge: BehindCamera looks from the side of the
 * wall at him. At a wall the eye is 25 units in front of it and 2 up, and looks at a point 5 above him. If he hangs, it is 18
 * away from the wall and 18 above the edge.
 *
 * When he leans out to look around the corner, the view goes with his head to the side (twice as far) and the right stick turns
 * it around him, up to 45 degrees; the point it looks at then moves into the plane of the wall in which he stands.
 */
extern "C" void mgsPlayer_updateBehindCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    Vec lookAt = self->position;
    view->lookAt.quad = (u128)lookAt;
    Vec from = self->position;
    view->eye.quad = (u128)from;
    Vec eye;
    Vec displacement;
    if (self->flags & MGS_PLAYER_HANGS) {
        Vec retreat = scale(self->cameraNormal, 2.0f);
        Vec down = (Vec)makeVec(0.0f, -2.0f, 0.0f, 0.0f);
        retreat = add(retreat, down);
        view->lookAt.quad = bits(subtract(lookAt, retreat));

        /* matching device: (0, 18, 0, 0); the vector input that is named twice keeps two places on the stack. */
        u128 half, zeros;
        asm("ppacw %0,%1,%2" : "=r"(half) : "r"(18.0f), "r"(0.0f), "j"(down), "j"(down));
        asm("ppacw %0,%1,%2" : "=r"(zeros) : "r"(0.0f), "r"(0.0f));
        u128 sum = (u128)__builtin_mips5900_ppacw((VecWords)zeros, (VecWords)half);
        Vec rise = (Vec)sum;
        Vec position = self->position;
        VecWords edge = (VecWords)self->wallPosition.quad;
        f32 height = firstLane((Vec)__builtin_mips5900_prot3w(edge));
        Vec atEdge = withHeight(position, height);
        Vec forward = scale(self->cameraNormal, 18.0f);
        displacement = add(atEdge, forward);
        eye = add(displacement, rise);
    } else {
        Vec raised = (Vec)makeVec(0.0f, 5.0f, 0.0f, 0.0f);
        Vec rise = (Vec)makeVec(0.0f, 2.0f, 0.0f, 0.0f);
        view->lookAt.quad = bits(add(lookAt, raised));
        Vec forward = scale(self->cameraNormal, 25.0f);
        displacement = add(forward, rise);
        eye = add(from, displacement);
    }
    view->eye.quad = (u128)eye;
    mgsCamera_keepOutOfWallsBehind(view, self->ignoredObject);

    if (self->flags & MGS_PLAYER_PEEKS) {
        Matrix head;
        simd::Octaword point = D_006F9010;
        Puppet_getMarkMatrixByName(self, point, &head);
        Vec lean = withHeight(subtract(head.row[3], self->position), 0.0f);
        f32 distance = __builtin_sqrtf(dot(lean, lean)) * 1.9753964f;
        Vec side = scale(crossDirection(self->wallNormal, freshUpAxis()), self->peeking);
        moveBy(view, scale(normalized(side), distance));

        /* head becomes the axes of the wall, with the head as the position. */
        Matrix toWall, turned;
        VecWords normal = (VecWords)self->wallNormal.quad;
        head.row[2].quad = (u128)normal;
        Vec up = freshUpAxis();
        head.row[1] = up;
        head.row[0] = crossDirection((Vec)normal, up);
        Matrix_invert(&toWall, &head);
        VecWords localLookAt = (VecWords)turnFrom(toWall, view->lookAt);
        VecWords localEye = (VecWords)turnFrom(toWall, view->eye);
        setIdentity(turned);
        f32 angle = firstLane((Vec)self->rightStick.quad) * self->rightStickLength * -0.7853982f * withoutSign(self->peeking);
        turned = rotationY(angle);
        Matrix_multiply(&head, &head, &turned);

        /* matching device: from here to the end the vectors lie in certain registers of the vector unit, and the empty
         * statements decide which copy of a value goes on. */
        register Vec target asm("vf4") = (Vec)localLookAt;
        register Vec stand asm("vf5") = (Vec)localEye;
        asm("" : "+j"(target), "+j"(stand));
        register Vec nothing asm("vf3") = subtract(vecUnit, vecUnit);
        asm("" : "+j"(nothing));
        Vec worldTarget = turnFrom(head, target);
        asm("" : "=j"(target) : "0"(worldTarget));
        view->lookAt.quad = (u128)target;
        register Vec worldEye asm("vf6");
        asm("" : "=j"(worldEye) : "0"(turnFrom(head, stand)));
        view->eye.quad = (u128)worldEye;

        /* Where does the way from the eye through lookAt meet the plane of the wall in which the player stands? */
        register Vec way asm("vf7");
        asm("" : "=j"(way) : "0"(subtract(target, worldEye)));
        register Vec out asm("vf5") = self->wallNormal;
        asm("" : "+j"(out));
        register Vec inwards asm("vf2") = subtract(nothing, out);
        Vec gap = subtract(self->position, worldEye);
        register Vec copy asm("vf3") = __builtin_mips5900_vmove(15, inwards, inwards);
        asm("" : "+j"(inwards), "+j"(copy));
        f32 wayInwards = dot(inwards, way);
        f32 gapInwards = dot(copy, gap);
        asm("" : "=j"(target) : "0"(add(scale(way, gapInwards / wayInwards), worldEye)) : "vf7");
        view->lookAt.quad = (u128)target;
        mgsCamera_keepOutOfWallsBehind(view, self->ignoredObject);
    }
}

/* ---- The camera of the stage, by the names of its views ---- */

extern "C" u128 mgsCamera_getEye(const simd::Octaword *name)
{
    return mgsCamera_findView(name)->eye;
}

extern "C" u128 mgsCamera_getLookAt(const simd::Octaword *name)
{
    return mgsCamera_findView(name)->lookAt;
}

extern "C" void mgsCamera_setEye(const simd::Octaword *name, u128 eye)
{
    mgsCamera_findView(name)->eye = eye;
}

extern "C" void mgsCamera_setLookAt(const simd::Octaword *name, u128 lookAt)
{
    mgsCamera_findView(name)->lookAt = lookAt;
}

/* Makes the camera of a stage. The caller, the constructor of the player, puts it into the list of cameras and uses it. */
extern "C" MGSCamera *MGSCamera_create(const simd::Octaword *name)
{
    MGSCamera *self = (MGSCamera *)_Znwj(sizeof(MGSCamera));
    MGSCamera_construct(self, name);
    return self;
}

extern "C" void mgsCamera_updateZones(const simd::Vector *position)
{
    if (mgsCamera)
        MGSCamera_updateZones(mgsCamera, *position);
}

extern "C" s32 mgsCamera_addView(const simd::Octaword *name, const simd::Vector &eye, const simd::Vector &lookAt,
                                 const simd::Vector &up, u16 priority)
{
    if (mgsCamera)
        return MGSCamera_addView(mgsCamera, name, eye, lookAt, up, priority);
    return -1;
}

extern "C" void mgsCamera_removeView(const simd::Octaword *name)
{
    if (mgsCamera)
        MGSCamera_removeView(mgsCamera, name);
}

extern "C" MGSCameraView *mgsCamera_findView(const simd::Octaword *name)
{
    if (mgsCamera)
        return MGSCamera_findView(mgsCamera, name);
    return 0;
}

extern "C" MGSCameraPose *mgsCamera_getPose()
{
    return mgsCamera ? &mgsCamera->pose : 0;
}

extern "C" void mgsCamera_startView(const simd::Octaword *name, s32 change)
{
    MGSCamera *camera = mgsCamera;
    if (camera) {
        MGSCameraView *view = MGSCamera_findView(camera, name);
        if (view) {
            camera->change = change;
            camera->changeUnused = 0;
            view->active |= 1;
        }
    }
}

extern "C" void mgsCamera_endView(const simd::Octaword *name, s32 change)
{
    if (mgsCamera)
        MGSCamera_endView(mgsCamera, name, change);
}

extern "C" void mgsCamera_shake(u128 center)
{
    MGSCamera *camera = mgsCamera;
    if (camera) {
        camera->shakeCenter = center;
        camera->shake = 5.0f;
    }
}

extern "C" void mgsCamera_ignoreObject(void *object)
{
    if (mgsCamera)
        mgsCamera->ignoredObject = object;
}

/* Where the camera of a new stage begins. */
extern "C" void mgsCamera_setPose(u128 eye, u128 lookAt, u128 up)
{
    MGSCamera *camera = mgsCamera;
    if (camera) {
        camera->pose.eye = eye;
        camera->pose.lookAt = lookAt;
        camera->pose.up = up;
    }
}

extern "C" MGSCameraZone *mgsCamera_addZone(const simd::Octaword *name, s32 kind, s32 priority, simd::Vector corner,
                                           simd::Vector otherCorner)
{
    if (!mgsCamera)
        return 0;
    return MGSCamera_addZone(mgsCamera, name, kind, priority, &corner, &otherCorner);
}

/* Not used: mgsCamera_addZoneWithPath takes its place. */
extern "C" void mgsCamera_addZoneWithPoints(const simd::Octaword *name, s32 number, simd::Vector corner, simd::Vector otherCorner,
                                            simd::Vector start, simd::Vector end, simd::Vector lookAtStart,
                                            simd::Vector lookAtEnd, simd::Vector eyeStart, simd::Vector eyeEnd)
{
    MGSCameraZone *zone = mgsCamera_addZone(name, 0, number + 0x41, corner, otherCorner);
    zone->path.start = start;
    zone->path.eyeEnd = eyeEnd;
    zone->path.end = end;
    zone->path.lookAtStart = lookAtStart;
    zone->path.lookAtEnd = lookAtEnd;
    zone->path.eyeStart = eyeStart;
    /* matching device: two empty statements that keep the order of the stores and of what is read back from the stack. */
    asm("" : "+m"(zone->path.eyeEnd.quad) : "m"(zone->path.start.quad));
    asm("" : "+m"(zone->path.eyeStart.quad) : "m"(zone->path.lookAtStart.quad), "m"(zone->path.eyeEnd.quad)
        : "s1", "s2", "s3", "$31");
}

/* For each box of the stage that has a view of its own, when the stage starts (MGSCameraPlaceVisitor_visit). */
extern "C" MGSCameraZone *mgsCamera_addZoneWithPath(const simd::Octaword *name, s32 number, u128 corner, u128 otherCorner,
                                                   const MGSCameraPath *path)
{
    simd::Vector a, b;
    a = corner;
    b = otherCorner;
    MGSCameraZone *zone = mgsCamera_addZone(name, 0, number + 0x41, a, b);
    zone->path.start = path->start.quad;
    zone->path.end = path->end.quad;
    zone->path.lookAtStart = path->lookAtStart.quad;
    zone->path.lookAtEnd = path->lookAtEnd.quad;
    zone->path.eyeStart = path->eyeStart.quad;
    zone->path.eyeEnd = path->eyeEnd.quad;
    return zone;
}

/* ---- MGSCamera ---- */

/* A copy of a name for one call. */
struct CopiedName : simd::Octaword {
    CopiedName(const simd::Octaword &name) { lo = name.lo; hi = name.hi; }
};
static inline MGSCameraView *findView(const simd::Octaword &name) { return mgsCamera_findView(&name); }

/* Adds a view that waits for its first values. */
static inline void addView(const simd::Octaword &name, s32 priority)
{
    mgsCamera_addView(&name, MadeVector(0.0f, 0.0f, 0.0f, 1.0f), MadeVector(0.0f, 0.0f, 1.0f, 1.0f),
                      MadeVector(0.0f, -1.0f, 0.0f, 0.0f), priority);
}

extern "C" void MGSCameraPose_construct(MGSCameraPose *self)
{
    self->eye = makeVec(0.0f, 20.0f, 50.0f, 1.0f);
    self->lookAt = makeVec(0.0f, 10.0f, 0.0f, 1.0f);
    self->up = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
    /* matching device: angles and startPosition were an array, whose elements have an empty constructor. */
    for (s32 i = 1; i != -1; --i) {}
}

extern "C" void MGSCamera_construct(MGSCamera *self, const simd::Octaword *name)
{
    Camera_construct_base(self, *name);
    *(const void ***)self = MGSCamera_vtable;
    MGSCameraPose_construct(&self->pose);
    self->shake = 0;
    self->views = 0;
    self->zones = 0;
    self->zoneView = 0;
    self->ignoredObject = 0;
    self->zoneActive = 0;
    self->change = MGS_CAMERA_CUT;
    mgsCamera = self;
}

/* Views of the same priority stand in the order in which they were added. */
extern "C" s32 MGSCamera_addView(MGSCamera *self, const simd::Octaword *name, const simd::Vector &eye, const simd::Vector &lookAt,
                                 const simd::Vector &up, u16 priority)
{
    MGSCameraView *before = self->views;
    MGSCameraView *view = (MGSCameraView *)_Znwj(sizeof(MGSCameraView));
    MGSCameraView_construct(view, name, eye, lookAt, up, priority);
    if (view == 0)
        return -1;
    if (self->views == 0 || priority < self->views->priority) {
        view->next = self->views;
        self->views = view;
        return 0;
    }
    while (before->next != 0) {
        if (priority < before->next->priority)
            break;
        before = before->next;
    }
    view->next = before->next;
    before->next = view;
    return 0;
}

/* The first zone also makes the view "LuaCamera". */
extern "C" MGSCameraZone *MGSCamera_addZone(MGSCamera *self, const simd::Octaword *name, s32 kind, s32 priority,
                                            const simd::Vector *corner, const simd::Vector *otherCorner)
{
    MGSCameraZone *before = self->zones;
    MGSCameraZone *zone = (MGSCameraZone *)_Znwj(sizeof(MGSCameraZone));
    MGSCameraZone_construct(zone, name, kind, priority, *corner, *otherCorner);
    if (zone == 0)
        return 0;
    if (self->zoneView == 0) {
        mgsCamera_addView(&(const simd::Octaword &)CopiedName(D_006F9050), MadeVector(0.0f, 0.0f, 0.0f, 1.0f),
                          MadeVector(0.0f, 0.0f, 1.0f, 1.0f), MadeVector(0.0f, -1.0f, 0.0f, 0.0f), 0x41);
        self->zoneView = findView(CopiedName(D_006F9070));
    }
    if (self->zones == 0 || priority < self->zones->priority) {
        zone->next = self->zones;
        self->zones = zone;
        return zone;
    }
    while (before->next != 0) {
        MGSCameraZone *next = before->next;
        if (priority < next->priority)
            break;
        before = next;
    }
    zone->next = before->next;
    before->next = zone;
    return zone;
}

static inline bool hasName(const MGSCameraView *view, const simd::Octaword *name)
{
    return sameName(view->name.lo, name->lo) && sameName(view->name.hi, name->hi);
}

/* A view at the head of the list is freed and then still read: an error of the original. Nothing calls this function. */
extern "C" void MGSCamera_removeView(MGSCamera *self, const simd::Octaword *name)
{
    MGSCameraView *view = self->views;
    if (view == 0)
        return;
    if (hasName(view, name)) {
        self->views = view->next;
        _ZdlPv(view);
    }
    while (view->next != 0) {
        MGSCameraView *next = view->next;
        if (hasName(next, name)) {
            view->next = next->next;
            _ZdlPv(next);
            return;
        }
        view = next;
    }
}

extern "C" MGSCameraView *MGSCamera_findView(MGSCamera *self, const simd::Octaword *name)
{
    MGSCameraView *view = self->views;
    while (view != 0) {
        if (strcmp((const char *)&view->name, (const char *)name) == 0)
            break;
        view = view->next;
    }
    return view;
}

extern "C" void MGSCamera_endView(MGSCamera *self, const simd::Octaword *name, s32 change)
{
    MGSCameraView *view = MGSCamera_findView(self, name);
    if (view == 0)
        return;
    u16 flags = view->active;
    if ((u8)(flags & 1)) {
        view->active = flags & ~1;
        self->change = change;
        self->changeUnused = 0;
    }
}

/* A flag of a zone or of the camera. matching device: the answers are bytes, or the original masks them. */
static inline bool isAnySet(const u32 &flags, u32 mask) { return (flags & mask) != 0; }
static inline u8 isSet(const u32 &flags) { return isAnySet(flags, 1); }
static inline u8 isClear(const u32 &flags) { return !(*(const u8 *)&flags & 1); }

/*
 * Every frame: moves the view "LuaCamera" as the zones want it that the player is in. The view begins (at once) when he comes
 * into the first of them and ends when he has left all.
 */
extern "C" void MGSCamera_updateZones(MGSCamera *self, u128 position)
{
    Vec eye;
    Vec lookAt;
    bool found = false;

    for (MGSCameraZone *zone = self->zones; zone; zone = zone->next) {
        bool left;
        if ((left = (!MGSCameraZone_contains(zone, position) && isSet(zone->flags))))
            zone->flags &= ~MGS_ZONE_ACTIVE;
        if (isSet(zone->flags)) {
            if (zone->kind == 0) {
                Vec *toEye = &eye;
                Vec *toLookAt = &lookAt;
                /* matching device: both addresses are made before the other arguments. */
                asm("" : "+r"(toEye), "+r"(toLookAt));
                MGSCameraZone_getView(zone, (Vec)position, toEye, toLookAt, false);
            }
            if (isClear(self->zoneActive)) {
                simd::Octaword name = D_006F9090;
                mgsCamera_startView(&name, MGS_CAMERA_CUT);
            }
            self->zoneView->eye = *(u128 *)&eye;
            self->zoneView->lookAt = *(u128 *)&lookAt;
            self->zoneActive |= 1;
            found = true;
        }
    }

    if (!found && isSet(self->zoneActive)) {
        simd::Octaword name = D_006F90B0;
        mgsCamera_endView(&name, MGS_CAMERA_CUT);
        self->zoneActive &= ~1;
    }
}

extern "C" void MGSCameraView_construct(MGSCameraView *self, const simd::Octaword *name, const simd::Vector &eye,
                                        const simd::Vector &lookAt, const simd::Vector &up, u16 priority)
{
    /* matching device: angles and startPosition were an array, whose elements have an empty constructor. The counter of that
     * loop is set early. */
    register s32 count asm("t5");
    u128 first = eye.quad;
    u128 low = name->lo;
    count = 1;
    asm("" : "+r"(count) : "r"(priority));
    self->eye.quad = first;
    self->name.lo = low;
    asm("" ::: "memory");
    u128 second = lookAt.quad;
    u128 high = name->hi;
    asm("" : "+r"(high) : "r"(second));
    self->lookAt.quad = second;
    self->name.hi = high;
    self->up.quad = up.quad;
    do { --count; } while (count != -1);
    self->priority = priority;
    self->angles.quad = D_006F90D0;
    self->active = 0;
    self->startPosition.quad = D_006F90E0;
}

/* The box between two corners. It also gets a view of its own name, which nobody uses. */
extern "C" void MGSCameraZone_construct(MGSCameraZone *self, const simd::Octaword *name, s32 kind, s32 priority, u128 corner,
                                        u128 otherCorner)
{
    /* matching device: the six points of the path were an array, whose elements have an empty constructor. */
    for (s32 i = 5; i != -1; --i) {}
    self->name = *name;
    Vec half = scale((Vec)corner, 0.5f);
    Vec otherHalf = scale((Vec)otherCorner, 0.5f);
    otherHalf = add(half, otherHalf);
    Vec middle = (Vec)withW((u128)otherHalf, 1.0f);
    self->center = middle;
    Vec size;
    self->halfSize = __builtin_mips5900_vabs(7, subtract(middle, (Vec)otherCorner), size);
    self->kind = kind;
    self->flags = 0;
    self->next = 0;
    self->priority = priority;
    addView(*name, priority);
}

/* Is this point in the box? Then the zone is marked as active. */
extern "C" bool MGSCameraZone_contains(MGSCameraZone *self, u128 position)
{
    volatile u128 unused[4];    /* matching device: the original keeps room for four vectors on the stack */
    s32 inside = 0;
    u128 size = self->halfSize;
    u128 point = bits(subtract((Vec)position, (Vec)self->center.quad));
    f32 halfZ = getZ(size), z = getZ(point);
    f32 halfY = getY(size), y = getY(point);
    f32 halfX = getX(size), x = getX(point);
    if (-halfX < x && x < halfX && -halfY < y && y < halfY && -halfZ < z && z < halfZ) {
        inside = 1;
        self->flags |= MGS_ZONE_ACTIVE;
    }
    return inside != 0;
}

/*
 * Where the camera stands in this zone when the player is at a position: how far is he along the path (positions before its
 * start and behind its end count as the ends)? eye and lookAt stand as far along their own lines. halfway: only half of the
 * way from the present values to there; nobody asks for it.
 */
extern "C" void MGSCameraZone_getView(const MGSCameraZone *self, Vec position, Vec *eye, Vec *lookAt, bool halfway)
{
    Vec offset = __builtin_mips5900_vsub(15, position, self->path.start, position);
    Vec path = subtract(self->path.end, self->path.start);
    f32 length = __builtin_sqrtf(dot(path, path));
    f32 done = dot(scale(path, 1.0f / length), offset);
    if (done < 0.0f)
        done = 0.0f;
    else
        done = done <? length;
    f32 part = done / length;

    Vec newLookAt = add(scale(self->path.lookAtStart, 1.0f - part), scale(self->path.lookAtEnd, part));
    newLookAt = (Vec)withW((u128)newLookAt, 1.0f);
    Vec newEye = add(scale(self->path.eyeStart, 1.0f - part), scale(self->path.eyeEnd, part));
    newEye = (Vec)withW((u128)newEye, 1.0f);
    if (halfway) {
        *lookAt = scale(add(*lookAt, newLookAt), 0.5f);
        *eye = scale(add(*eye, newEye), 0.5f);
    } else {
        *lookAt = newLookAt;
        *eye = newEye;
    }
}

MGSCamera::~MGSCamera()
{
    for (MGSCameraView *view = views; view;) {
        MGSCameraView *next = view->next;
        _ZdlPv(view);
        view = next;
    }
    for (MGSCameraZone *zone = zones; zone;) {
        MGSCameraZone *next = zone->next;
        _ZdlPv(zone);
        zone = next;
    }
    mgsCamera = 0;
}

extern "C" void MGSCamera_preDraw(MGSCamera *)
{
}

/* Every frame, but only while this camera is in use and the game does not stand still. */
extern "C" void MGSCamera_update(MGSCamera *self)
{
    if (D_00635548 == 0) {
        Camera *used = cameras_getCurrent();
        if (used == self)
            MGSCamera_followView((MGSCamera *)used);
    }
}

/* The first active view of the list. */
static inline MGSCameraView *activeView(MGSCamera *self)
{
    MGSCameraView *view = self->views;
    while (view) {
        if (view->isActive())
            break;
        view = view->next;
    }
    return view;
}

/* A part of the way from the pose of the camera to a view. */
static inline void goTowards(MGSCamera *self, const MGSCameraView *view, f32 part)
{
    f32 rest = 1.0f - part;
    self->pose.eye = add(scale(self->pose.eye, rest), scale(view->eye, part));
    self->pose.lookAt = add(scale(self->pose.lookAt, rest), scale(view->lookAt, part));
    self->pose.up = add(scale(self->pose.up, rest), scale(view->up, part));
}

static inline f32 squareDistance(Vec a, Vec b)
{
    Vec d = subtract(a, b);
    return Vector_dot(d, d);
}

static inline bool isThere(const MGSCamera *self, const MGSCameraView *view, f32 squareLimit)
{
    bool there = false;
    if (squareDistance(self->pose.eye, view->eye) < squareLimit && squareDistance(self->pose.lookAt, view->lookAt) < squareLimit)
        there = true;
    return there;
}

static inline bool isSameName(const simd::Octaword &a, const simd::Octaword &b)
{
    bool same = false;
    if (sameName(a.lo, b.lo))
        same = sameName(a.hi, b.hi);
    return same;
}

/* The square of a length in the lane x. */
static inline Vec squares(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}
/* matching device: the reference keeps this square apart from the one that the caller compares with 0. */
static inline f32 inverseLengthOf(const Vec &v)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, squares(v, v), 1));
}

/* matching device: normalized() as a macro: the square and the result share one variable. */
#define NORMALIZE(out, v) do { \
        out = __builtin_mips5900_vmul(15, v, v, out); \
        out = __builtin_mips5900_vaddbc(11, out, out, 2, out); \
        out = __builtin_mips5900_vaddbc(15, out, out, 4, out); \
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, out, 1)); \
        out = __builtin_mips5900_vmulf(15, v, inverse, out); \
    } while (0)

/*
 * One frame of the camera: it goes to the first active view (MGSCameraChange says how), shakes after an explosion, and hands
 * its eye, lookAt and up to the class Camera.
 *
 * It shakes by turning the direction in which it looks around a random axis, at first by 2.5 degrees. The further away the
 * explosion is than 50 units, the less it shakes, down to a tenth from 69 units on.
 */
extern "C" void MGSCamera_followView(MGSCamera *self)
{
    MGSCameraView *view = activeView(self);
    if (!view)
        return;

    switch (self->change) {
    case MGS_CAMERA_CUT:
        *(u128 *)&self->pose.eye = *(u128 *)&view->eye;
        *(u128 *)&self->pose.lookAt = *(u128 *)&view->lookAt;
        *(u128 *)&self->pose.up = *(u128 *)&view->up;
        break;
    case MGS_CAMERA_FOLLOW:
        goTowards(self, view, 0.2f);
        break;
    case MGS_CAMERA_FAST:
        goTowards(self, view, 0.2f);
        if (isThere(self, view, 0.01f))
            self->change = MGS_CAMERA_CUT;
        break;
    case MGS_CAMERA_SLOW:
        goTowards(self, view, 0.08f);
        if (isThere(self, view, 0.1f))
            self->change = MGS_CAMERA_CUT;
        break;
    default:
        self->change = MGS_CAMERA_CUT;
        break;
    }

    if (isSameName(view->name, Octaword_fromText(D_006F90F8)))
        MGSCamera_keepOutOfWalls(self);

    Vec forward = subtract(self->pose.lookAt, self->pose.eye);
    u128 straight = (u128)forward;
    if (self->shake > 0.0f) {
        f32 x = Random_float(&gameRandom, -1.0f, 1.0f);
        f32 y = Random_float(&gameRandom, -1.0f, 1.0f);
        f32 z = Random_float(&gameRandom, -1.0f, 1.0f);
        u128 axis = makeVec(x, y, z, 0.0f);
        if (firstLane(squares(asVec(axis), asVec(axis))) != 0.0f)
            axis = bits(scale(asVec(axis), inverseLengthOf(asVec(axis))));
        Vec away = subtract(self->pose.eye, self->shakeCenter);
        f32 weight = Vector_dot(away, away);         /* the square of the distance */
        if (weight < 2500.0f) {
            weight = 1.0f;
        } else {
            weight -= 2500.0f;
            weight = 1.0f - weight * 0.0004f;
            weight = weight >? 0.1f;
        }
        Vec around;
        NORMALIZE(around, asVec(axis));
        Matrix turned = rotation(axisTurn(around, self->shake * weight * 0.00872664526f * 0.5f));
        forward = turnFrom(turned, (Vec)straight);
        self->shake *= 0.88f;
        if (self->shake < 0.01f)
            self->shake = -1.0f;
    }
    self->pose.lookAt = add(forward, self->pose.eye);

    /* Straight down is no direction with an up: the eye moves a little to the side then. */
    Vec backward;
    Vec offset = subtract(self->pose.eye, self->pose.lookAt);
    NORMALIZE(backward, offset);
    if (firstLane(squares(backward, upAxis())) > 0.999f)
        self->pose.eye = subtract(self->pose.eye, (Vec)makeVec(0.0f, 0.0f, 0.01f, 0.0f));
    self->eye = withW(self->pose.eye, 1.0f);
    self->lookAt = withW(self->pose.lookAt, 1.0f);
    self->up = self->pose.up;
}

/* A number without its sign. */
static inline f32 absolute(f32 x)
{
    f32 r;
    /* matching device: one instruction, whose place the compiler does not choose before. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/*
 * While NormalCamera is active: the eye goes one unit in front of a wall between it and the point it looks at. A wall that
 * leans, and the ground, do not count from the one side; from the other side only they count.
 */
extern "C" void MGSCamera_keepOutOfWalls(MGSCamera *self)
{
    MGSCameraPose *view = &self->pose;
    WallBetween fromTarget, fromEye;
    f32 zero = 0.0f;

    constructWallHitLate(&fromTarget, self->pose.lookAt, self->pose.eye, self->ignoredObject, zero, 4, false);
    if (fromTarget.found) {
        /* matching device: the normal without its x is made in two halves around the call. */
        Vec normal = vectorWithW(fromTarget.normal, zero);
        s128 pair = xBesideX(normal, zero);
        s128 high = m2c_ee_pcpyud((s128)normal, (s128)normal);
        s128 low = m2c_ee_prot3w(pair);
        f32 upwards = Vector_dot(normal, upAxis());
        asm("" : "+r"(low) : "r"(low), "r"(high));
        Vec flat = (Vec)m2c_ee_pcpyld(high, low);
        if (upwards <= 0.001f)
            self->pose.eye = add(vectorWithW(fromTarget.point, 1.0f), scale(flat, 1.0f));
    }
    zero = 0.0f;                /* matching device: once more, so that it stays in one register */
    constructWallHitLate(&fromEye, view->eye, view->lookAt, self->ignoredObject, zero, 4, false);
    if (fromEye.found) {
        /* The normal of the first wall, not of this one: probably an error of the original. */
        Vec normal = vectorWithW(fromTarget.normal, zero);
        s128 pair = xBesideX(normal, zero);
        s128 high = m2c_ee_pcpyud((s128)normal, (s128)normal);
        s128 low = m2c_ee_prot3w(pair);
        f32 upwards = Vector_dot(normal, upAxis());
        Vec flat = (Vec)m2c_ee_pcpyld(high, low);
        if (absolute(upwards) > 0.001f)
            view->eye = subtract(vectorWithW(fromEye.point, 1.0f), scale(flat, 1.0f));
    }
    keepInFront(view);
}

