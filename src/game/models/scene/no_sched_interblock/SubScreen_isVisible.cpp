/*
 * Whether a model can be seen in a small screen.
 */

#include "game/models/scene_math.h"

static inline f32 getLane(u128 v, s32 index)
{
    u128 t;
    /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(v));
    return getX(t);
}

static inline f32 getW(u128 v) { return getX(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }

/* matching device: makes the reference in memory, but reads the lane from the vector in a register. */
struct LaneOf {
    Vector *vector;
    s32 index;

    LaneOf(Vector *vector, s32 index) : vector(vector), index(index) {}
    f32 of(u128 v) const { return getLane(v, index); }
};

/* The point multiplied by a matrix. */
static inline u128 transform(u128 x, u128 y, u128 z, u128 w, u128 point)
{
    Floats sum, o;
    sum = __builtin_mips5900_vmulbc(15, (Floats)x, (Floats)point, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Floats)y, (Floats)point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Floats)z, (Floats)point, 4, sum);
    o = __builtin_mips5900_vmaddbc(15, sum, (Floats)w, vf0, 8, o);
    return (u128)o;
}

/* matching device: the first lane is read by the caller, before it stores the depth; here is only its reference. */
static inline u8 anyBelow(Vector &v, u128 quad, f32 first, f32 limit)
{
    if ((LaneOf(&v, 0), first) < limit || LaneOf(&v, 1).of(quad) < limit || LaneOf(&v, 2).of(quad) < limit ||
        LaneOf(&v, 3).of(quad) < limit)
        return true;
    return false;
}

/* Whether some of the sphere (radius in the last lane) is inside the four sides of the view of the screen. Also gives its
 * distance along the view, if depth is not 0. */
extern "C" bool SubScreen_isVisible(SubScreen *self, u128 sphere, f32 *depth)
{
    u128 inView = transform(self->toView.row[0].quad, self->toView.row[1].quad, self->toView.row[2].quad, self->toView.row[3].quad, sphere);
    u128 quad = transform(self->toSides.row[0].quad, self->toSides.row[1].quad, self->toSides.row[2].quad, self->toSides.row[3].quad, sphere);
    Vector sides;
    sides.quad = quad;
    f32 limit = -getW(sphere);
    f32 first = getLane(quad, 0);
    f32 z = getZ(inView);
    if (depth)
        *depth = z;
    u8 isOutside = anyBelow(sides, quad, first, limit);
    /* matching device: keeps the vector in memory until here. */
    asm("" : : "r"(&sides));
    return !isOutside;
}
