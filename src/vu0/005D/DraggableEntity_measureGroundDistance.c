#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/DraggableEntity.h"

typedef float Vec __attribute__((vector_size(16)));

/* The stack result has a position at 0 and a flag at 0x2C. */
void LineHit_construct(void *, s128, s128, s32, s32, s32);
f32 Vector_dot(s128, s128);
void Timer_set(f32 *, f32);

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

/* Casts a ray 20 units down from the position; stores and returns Timer_set of the hit distance (of 0 on a miss). */
f32 DraggableEntity_measureGroundDistance(DraggableEntity *self)
{
    u8 result[0x30] __attribute__((aligned(16)));
    f32 hit;
    f32 miss;
    f32 zero = 0.0f;
    /* matching device: the 1.0f lane value lives in t4, as retail */
    register f32 one asm("t4") = 1.0f;
    s128 offset = m2c_ee_ppacw(m2c_ee_ppacw_bits(one, zero), m2c_ee_ppacw_bits(-20.0f, zero));
    s128 pos = self->position;
    s128 below = Add(pos, offset);
    LineHit_construct(result, SetW(pos, one), SetW(below, one), 0, 0, 0);
    if (result[0x2C]) {
        s128 d = Sub(self->position, *(s128 *)result);
        Timer_set(&hit, __builtin_sqrtf(Vector_dot(d, d)));
        self->groundDistance = hit;
    } else {
        Timer_set(&miss, zero);
        self->groundDistance = miss;
    }
    return self->groundDistance;
}
