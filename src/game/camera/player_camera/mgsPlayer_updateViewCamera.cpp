/*
 * The view from the player's eyes (../player_camera.cpp has the other views).
 * matching device: -fno-cse-follow-jumps reads the angle again for its upper limit.
 */
#include "game/camera/player_camera.h"
#include "game/camera/turns.h"
#include "m2c_ee_packed.h"

extern "C" {
extern const simd::Octaword D_006F8F20, D_006F8F40;     /* "mark_ref": the head */
extern const char D_006F8F60[];                         /* "reverse_vaxis_flag" */

/* The matrix of a point of the player's own model, */
s32 Puppet_getMarkMatrixByName(MGSPlayerView *self, const simd::Octaword &point, Matrix *out);
/* and of a point of another model, which first gives the object that knows its points. */
void *Model_getMarks(void *model);
s32 LocatorSet_getMatrixByName(void *points, const simd::Octaword &point, Matrix *out);

void *getGameValues();                                  /* the settings of the player's saved game */
simd::Octaword Octaword_fromText(const char *text);
s32 Variables_getNumber(void *settings, const simd::Octaword &name);  /* a setting that is on or off */
f32 simd_getX(u128 v);                              /* x, */
f32 simd_getZ(u128 v);                              /* z of a vector */
}

#define DEGREES 0.01745329f     /* one degree in radians */

/* matching device: vectors as integers, with the arithmetic in the register of the first one. */
static inline s128 plus(s128 a, s128 b)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vadd(15, v, (Vec)b, v);
}
static inline s128 minus(s128 a, s128 b)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vsub(15, v, (Vec)b, v);
}
static inline s128 times(s128 a, f32 factor)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vmulf(15, v, factor, v);
}
static inline s128 crossDirection(s128 a, s128 b)
{
    Vec v = cross((Vec)a, (Vec)b);
    v = __builtin_mips5900_vmulbc(8, vecUnit, vecUnit, 1, v);
    return (s128)v;
}
static inline s128 unit(s128 v)
{
    Vec d = normalized((Vec)v);
    return (s128)d;
}

static inline f32 firstLane(s128 v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 laneY(s128 v) { return firstLane(m2c_ee_prot3w(v)); }
static inline f32 laneZ(s128 v) { return firstLane(m2c_ee_pcpyud(v, 0)); }

/* The vector with another x, y or z. */
static inline s128 beside(s128 v, f32 value)
{
    s128 pair;
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(value), "r"(v));
    return pair;
}
static inline s128 withX(s128 v, f32 x) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(beside(v, x))); }
static inline s128 withHeight(s128 v, f32 y) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), beside(v, y)); }
static inline s128 withZ(s128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(beside(m2c_ee_pcpyud(v, v), z)), v); }

static inline bool isLess(f32 a, f32 b) { return a < b; }

static inline s128 turnAround(s128 axis, f32 halfAngle)
{
    f32 s = fastSin(halfAngle);
    return (s128)simd_withW((u128)times(axis, s), fastCos(halfAngle));
}

/* The turn by three angles: around x first, then y, then z. */
static inline s128 turnByAngles(s128 angles)
{
    s128 x = turnAround(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles) * 0.5f);
    s128 y = turnAround(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles) * 0.5f);
    s128 z = turnAround(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles) * 0.5f);
    return (s128)simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

/*
 * Every frame while the player looks around (L1 or L2): the eye of ViewCamera stands one unit above his head, or higher and
 * further back if he hangs from an edge, and looks 20 units ahead. The left stick turns the view up and down by up to 60
 * degrees; not more than 15 down if he crouches and 15 up in a hole. If he hangs, it also turns to the sides, up to 60; else
 * his body turns with the stick (not here). The first 30 frames the stick does nothing. A setting of the saved game reverses
 * it, all its directions.
 */
extern "C" void mgsPlayer_updateViewCamera(MGSPlayerView *self, const simd::Octaword *name)
{
    MGSCameraView *view = mgsCamera_findView(name);
    Matrix axes, turned, head;
    s128 direction;
    if (self->flags & MGS_PLAYER_IN_BOX) {
        simd::Octaword point = D_006F8F20;
        LocatorSet_getMatrixByName(Model_getMarks(self->boxModel), point, &head);
        direction = head.row[2].quad;
    } else {
        simd::Octaword point = D_006F8F40;
        Puppet_getMarkMatrixByName(self, point, &head);
        Vec up, again;
        /* matching device: the axis (0, 1, 0) is made twice, in two registers. */
        asm("" : "=j"(up), "=j"(again));
        up = __builtin_mips5900_vsub(13, vecUnit, vecUnit, up);
        up = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, up);
        again = __builtin_mips5900_vsub(13, vecUnit, vecUnit, again);
        again = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, again);
        direction = unit(crossDirection((s128)again, crossDirection(self->direction.quad, (s128)up)));
    }

    f32 height = laneY(head.row[3].quad);
    s128 eye = plus(withHeight(self->position.quad, height + 1.0f), head.row[2].quad);
    if (self->flags & MGS_PLAYER_HANGS)
        eye = minus(withHeight(self->position.quad, height + 4.2f), times(head.row[2].quad, 2.0f));
    view->eye.quad = eye;

    if (self->cameraDelay <= 0) {
        f32 sign = 1.0f;
        void *settings = getGameValues();
        if ((u8)Variables_getNumber(settings, Octaword_fromText(D_006F8F60)))
            sign = -1.0f;
        view->angles.quad = plus(view->angles.quad, times(times(self->stick.quad, self->stickLength), sign));
    }

    s32 flags = self->flags;
    f32 lowest = -60.0f, highest = 60.0f;
    if (flags & MGS_PLAYER_CROUCHES)
        lowest = -15.0f;
    if (flags & MGS_PLAYER_IN_HOLE)
        highest = 15.0f;
    if (isLess(laneZ(view->angles.quad), lowest))
        view->angles.quad = withZ(view->angles.quad, lowest);
    else if (isLess(highest, laneZ(view->angles.quad)))
        view->angles.quad = withZ(view->angles.quad, highest);

    s128 angles = m2c_ee_vec4_bits(-(laneZ(view->angles.quad) * DEGREES), 0.0f, 0.0f, 0.0f);
    if (flags & MGS_PLAYER_HANGS) {
        lowest = -60.0f;
        highest = 60.0f;
        if (isLess(firstLane(view->angles.quad), lowest))
            view->angles.quad = withX(view->angles.quad, lowest);
        else if (isLess(highest, firstLane(view->angles.quad)))
            view->angles.quad = withX(view->angles.quad, highest);
        angles = withHeight(angles, firstLane(view->angles.quad) * DEGREES);
    }

    axes.row[2].quad = direction;
    axes.row[1].quad = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
    axes.row[3].quad = (u128)vecUnit;
    axes.row[0].quad = crossDirection(direction, axes.row[1].quad);
    turned = axes * rotation(turnByAngles(angles));
    view->lookAt.quad = plus(view->eye.quad, times(turned.row[2].quad, 20.0f));
}
