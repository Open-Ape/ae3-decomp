// func_004496A8: tells which way the player lies from the direction this object faces: 0 left, 1 ahead, 2 right,
// 3 behind. Field names are inferred from their use.
#include "common.h"

struct Vec4;
struct ElemRef {
    Vec4 &p;
    s32 i;
    ElemRef(Vec4 &p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};
struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(*this, i); }
};
inline ElemRef::operator f32() const
{
    s128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p.q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Boss {
#ifdef VERSION_SCPS_15096
    u8 pad[0xF0];
#else
    u8 pad[0x100];
#endif
    s128 position;
    Vec4 facing;
};

extern "C" {
f32 func_001051C0(f32, f32);
s128 func_001063BC(s128);
}

static inline f32 Remainder(f32 a, f32 b)
{
    f32 q = a / b;
    /* matching device: truncate with the FPU-only conversion pair. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return a - q * b;
}

/* Wraps an angle into -pi..pi. */
static inline f32 Wrap(f32 a)
{
    if (a < 0.0f) { return Remainder(a - 3.1415927f, 6.2831855f) + 3.1415927f; }
    a += 3.1415927f;
    a = Remainder(a, 6.2831855f);
    return a - 3.1415927f;
}

extern "C" s32 func_004496A8(Boss *self)
{
    Vec4 toward;
    toward.q = func_001063BC(self->position);
    f32 facing = func_001051C0(self->facing[0], self->facing[2]);
    f32 angle = Wrap(func_001051C0(toward[0], toward[2]) - facing);
    if (angle < -2.3f)
        return 3;
    if (angle < -0.76f)
        return 0;
    if (angle < 0.76f)
        return 1;
    if (angle < 2.3f)
        return 2;
    return 3;
}
