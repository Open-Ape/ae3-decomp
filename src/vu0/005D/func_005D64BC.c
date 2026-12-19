#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

typedef struct {
    u8 pad0[0x30];
    s128 pos;
    u8 pad40[0x338 - 0x40];
    f32 distance;
} Self;

/* The stack result has a position at 0 and a flag at 0x2C. */
void func_0029023C(void *, s128, s128, s32, s32, s32);
f32 func_004748AC(s128, s128);
void func_0037A6DC(f32 *, f32);

static inline s128 Add(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;
    return (s128)__builtin_mips5900_vadd(15, x, y, x);
}

static inline s128 Sub(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;
    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

/* matching device: set the w lane through ppacw, prot3w and pcpyld, as retail */
static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* Casts a ray 20 units down from the position; stores and returns func_0037A6DC of the hit distance (of 0 on a miss). */
f32 func_005D64BC(Self *self)
{
    u8 result[0x30] __attribute__((aligned(16)));
    f32 hit;
    f32 miss;
    f32 zero = 0.0f;
    /* matching device: the 1.0f lane value lives in t4, as retail */
    register f32 one asm("t4") = 1.0f;
    s128 offset = m2c_ee_ppacw(m2c_ee_ppacw_bits(one, zero), m2c_ee_ppacw_bits(-20.0f, zero));
    s128 pos = self->pos;
    s128 below = Add(pos, offset);
    func_0029023C(result, SetW(pos, one), SetW(below, one), 0, 0, 0);
    if (result[0x2C]) {
        s128 d = Sub(self->pos, *(s128 *)result);
        func_0037A6DC(&hit, __builtin_sqrtf(func_004748AC(d, d)));
        self->distance = hit;
    } else {
        func_0037A6DC(&miss, zero);
        self->distance = miss;
    }
    return self->distance;
}
