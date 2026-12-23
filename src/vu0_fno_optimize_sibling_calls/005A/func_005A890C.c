/* matching device: enable VU registers and disable sibling calls so both paths share the epilogue. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
/* The two-word state and actor fields are inferred from the loads and stores. */
typedef struct { s32 a, b; } State;
/* matching device: keep the two state loads ordered. */
extern const volatile State D_00710780;
s32 func_0033CF44(void *);
s32 func_00351218(void *);
u128 func_0047DACC(u128, f32);

static inline Vec advance(void *actor)
{
    f32 y = M2C_FIELD(actor, f32 *, 0x24C);
    Vec step = (Vec)func_0047DACC(M2C_FIELD(actor, u128 *, 0x210), y);
    step = __builtin_mips5900_vmulf(15, step, M2C_FIELD(actor, f32 *, 0x460), step);
    step = __builtin_mips5900_vmulf(15, step, 1.0f, step);
    step = (Vec)func_0047DACC((u128)step, 0.0f);
    /* matching device: keep the position in its own VU register. */
    register Vec pos asm("vf1") = M2C_FIELD(actor, volatile Vec *, 0x780);
    return __builtin_mips5900_vadd(15, pos, step, pos);
}

static inline f32 clamp(f32 value, f32 low, f32 high)
{
    /* matching device: use the EE floating-point maximum. */
    __asm__("max.s %0,%1,%2" : "=f"(value) : "f"(value), "f"(low));
    /* matching device: use the EE floating-point minimum. */
    __asm__("min.s %0,%1,%2" : "=f"(value) : "f"(value), "f"(high));
    return value;
}

s32 func_005A890C(void *self)
{
    void *actor = M2C_FIELD(self, void **, 0x20);
    Vec next = advance(actor);
    f32 limit = 359.63998f;
    f32 low;

    /* matching device: stage the state address in t5 before reading the active flag. */
    register const volatile State *pair asm("t5") = &D_00710780;
    /* matching device: form the lower bound after the vector sum and before the flag load. */
    __asm__("neg.s %0,%1" : "=f"(low) : "f"(limit), "j"(next), "r"(pair) : "memory");
    s32 active = M2C_FIELD(actor, s32 *, 0x84C);
    M2C_FIELD(actor, Vec *, 0x780) = next;
    if (!active) {
        s32 first = D_00710780.a;
        s32 second = pair->b;
        M2C_FIELD(self, s32 *, 0x2C) = first;
        M2C_FIELD(self, s32 *, 0x30) = second;
        return func_00351218(self);
    } else {
        M2C_FIELD(actor, f32 *, 0x244) = 0.0f;
        M2C_FIELD(actor, f32 *, 0x240) = 0.0f;
        f32 angle = clamp(M2C_FIELD(actor, f32 *, 0x24C) + -5.0f, low, limit);
        M2C_FIELD(actor, f32 *, 0x24C) = angle;
        M2C_FIELD(actor, f32 *, 0x254) = angle;
        M2C_FIELD(actor, f32 *, 0x250) = angle;
        return func_0033CF44(self);
    }
}
