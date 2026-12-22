/* matching device: -mvu0-use-vf1-vf31 also sets the register save order here; the default flags do not match. */
#include "common.h"

/* One lane of a vector: the vector's address and the lane number. */
struct Lane {
    const u128 *const v;
    const s32 i;
    Lane(const u128 *v_, s32 i_) : v(v_), i(i_) {}
    operator f32() const;
};

/* matching device: move the low word of a quadword to a float register. */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(*v));
    return GetX(t);
}

extern "C" {
f32 func_0010C3DC(f32 x, f32 z); /* the angle of (x, z) */
f32 func_00106E84(u128 a, u128 b);
}

/* Drops the fraction. */
static inline f32 Trunc(f32 x)
{
    f32 r;
    /* matching device: truncate entirely in floating point registers. */
    __asm__("cvt.w.s %0,%1" : "=f"(r) : "f"(x));
    /* matching device: convert back as a separate step, which sets the register order of the caller. */
    __asm__("cvt.s.w %0,%1" : "=f"(r) : "f"(r));
    return r;
}

static inline f32 Fmod(f32 a, f32 b)
{
    return a - Trunc(a / b) * b;
}

/* Wraps an angle into -pi..pi. */
static inline f32 WrapAngle(f32 a)
{
    if (a < 0.0f) {
        return Fmod(a - 3.14159265359f, 6.28318530718f) + 3.14159265359f;
    }
    return Fmod(a + 3.14159265359f, 6.28318530718f) - 3.14159265359f;
}

static inline Lane At(const u128 &v, s32 i) { return Lane(&v, i); }

/* The signed angle about Y between two directions. */
f32 func_00106E84(u128 a, u128 b)
{
    f32 first = func_0010C3DC(At(a, 0), At(a, 2));
    f32 second = func_0010C3DC(At(b, 0), At(b, 2));
    return WrapAngle(first - second);
}
