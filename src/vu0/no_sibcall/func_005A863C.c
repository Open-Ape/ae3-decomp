/* matching device: -fno-optimize-sibling-calls keeps the final calls before the shared epilogue. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s32 a, b; } State;
extern const State D_00710730;
s32 func_0033CF44(void *);
s32 func_00351218(void *);
void func_00343FB8(void *);
u128 func_0047DACC(u128, f32);

static inline void advance(void *actor)
{
    Vec step = (Vec)func_0047DACC(M2C_FIELD(actor, u128 *, 0x210), M2C_FIELD(actor, f32 *, 0x24C));
    step = __builtin_mips5900_vmulf(15, step, M2C_FIELD(actor, f32 *, 0x460), step);
    step = __builtin_mips5900_vmulf(15, step, 1.1f, step);
    step = (Vec)func_0047DACC((u128)step, 0.0f);
    Vec pos = M2C_FIELD(actor, Vec *, 0x780);
    M2C_FIELD(actor, Vec *, 0x780) = __builtin_mips5900_vadd(15, pos, step, pos);
}

s32 func_005A863C(void *self)
{
    void *actor = M2C_FIELD(self, void **, 0x20);
    if (!M2C_FIELD(actor, s32 *, 0x84C)) {
        M2C_FIELD(self, State *, 0x2C) = D_00710730;
        return func_00351218(self);
    } else {
        if (M2C_FIELD(actor, s32 *, 0x7D0) <= 0) {
            func_00343FB8(actor);
            M2C_FIELD(actor, f32 *, 0x240) = 0.0f;
            M2C_FIELD(actor, f32 *, 0x244) = 0.0f;
            f32 angle = M2C_FIELD(actor, f32 *, 0x24C) + -3.0f;
            M2C_FIELD(actor, f32 *, 0x24C) = angle;
            M2C_FIELD(actor, f32 *, 0x254) = angle;
            M2C_FIELD(actor, f32 *, 0x250) = angle;
        }
        advance(M2C_FIELD(self, void **, 0x20));
        return func_0033CF44(self);
    }
}
