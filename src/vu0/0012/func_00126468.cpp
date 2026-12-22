#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring vector code. */
struct Vec4;

extern "C" {
f32 atan2f(f32, f32);
f32 func_0036DA14(f32); /* sine */
f32 func_0036DBF4(f32); /* cosine */
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    s128 raw() const;
    f32 shared() const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    explicit Vec4(u128 v) { q = v; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

/* The low word of a register as a float. */
inline f32 low(s128 bits)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(bits));
    return f;
}

/* The vector rotated so that this lane is the low word. */
inline s128 Lane::raw() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    return t;
}

inline Lane::operator f32() const { return low(raw()); }

/* The plain copy and the lane updates call the shared code. */
inline f32 Lane::shared() const { return func_0044BD5C(vector->q, index); }
inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }

/* The point one unit away from `from`, in the horizontal plane, on the side of `to`. */
extern "C" u128 func_00126468(void *unused, u128 fromBits, u128 toBits)
{
    Vec4 point;
    Vec4 from(fromBits), to(toBits);
    Lane fromX = from[0], toX = to[0], fromZ = from[2], toZ = to[2];

    /* matching device: the four lanes are read first and stay live together; two of them are pinned. */
    register s128 toXBits asm("$14") = toX.raw();
    register s128 toZBits asm("$12") = toZ.raw();
    s128 fromZBits = fromZ.raw();
    s128 fromXBits = fromX.raw();
    /* matching device: finish the four reads before the first conversion. */
    asm("" : "+r"(fromZBits), "+r"(toXBits), "+r"(toZBits), "+r"(fromXBits));
    f32 tz = low(toZBits);
    f32 fz = low(fromZBits);
    f32 fx = low(fromXBits);
    f32 tx = low(toXBits);

    f32 angle = atan2f(fx - tx, fz - tz);
    f32 x = -func_0036DA14(angle);
    f32 z = -func_0036DBF4(angle);
    point[0] = from[0] + x;
    point[1] = from[1].shared();
    point[2] = from[2] + z;
    return point.q;
}
