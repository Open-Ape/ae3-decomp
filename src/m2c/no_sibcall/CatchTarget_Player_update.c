/* matching device: -fno-optimize-sibling-calls for the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));

/* matching device: extract the low word of the rotated vector. */
static inline f32 GetY(Words v)
{
    f32 y;
    Words rotated = __builtin_mips5900_prot3w(v);
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

f32 AngleTween_turn(void *, f32, f32, f32);
u128 Vector_withHeight(u128, f32);

/* Keeps the caught player stationary and spins the model at 600 degrees per second. */
void CatchTarget_Player_update(void *self)
{
    void *p = M2C_FIELD(self, void **, 0x6C);
    f32 zero = 0.0f;
    u128 v = Vector_withHeight(0, zero);
    f32 y = GetY((Words)(u128)0);
    M2C_FIELD(p, u128 *, 0x210) = v;
    M2C_FIELD(p, u128 *, 0x230) = v;
    M2C_FIELD(p, u128 *, 0x220) = v;
    M2C_FIELD(p, f32 *, 0x204) = zero;
    M2C_FIELD(p, f32 *, 0x200) = zero;
    M2C_FIELD(p, f32 *, 0x244) = zero;
    M2C_FIELD(p, f32 *, 0x240) = zero;
    M2C_FIELD(p, f32 *, 0x24C) = y;
    M2C_FIELD(p, f32 *, 0x254) = y;
    M2C_FIELD(p, f32 *, 0x250) = y;
    AngleTween_turn(p + 0x144, 10.471973f, -3.1415927f, 3.1415927f);
}
