/* matching device: -mvu0-use-vf1-vf31 and -fno-schedule-insns keep the argument
 * and the packed vector operations in order. -fno-optimize-sibling-calls keeps
 * the final calls on the shared return path. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct State State;
typedef struct Table Table;
State *func_0033E930(void *, u8, f32, f32);
void *func_00344D90(void *);
void func_0034823C(Table **, s32);
void func_00349B2C(void *, const char *);
u128 func_0047DACC(u128, f32);
s32 func_005AD580(void *);
s32 func_005AE524(void *, f32);
extern f32 D_00635484;
extern const char D_00711020[];

/* matching device: transfer -0.3f to the X lane used by vmulx. */
static inline Vec ScaleX(void)
{
    Vec scale;
    __asm__("qmtc2 %1,%0" : "=j"(scale) : "r"(0xBE99999AU));
    return scale;
}

s32 func_005AE3A4(void *self)
{
    /* matching device: set up f12 before loading the default factor. */
    register f32 duration asm("$f12") = 60.0f;
    u8 *actor = M2C_FIELD(self, u8 **, 0x20);
    f32 factor = 0.25f;
    s32 status = func_005AE524(self, duration);
    /* matching device: stage the lookup receiver before the conditional load. */
    register void *receiver asm("a0") = actor;
    if (status == 0) {
        factor = 1.0f;
    }
    void *node = M2C_FIELD(func_00344D90(receiver), void **, 8);
    void *part = M2C_FIELD(node, void **, 0x148);
    M2C_FIELD(part, f32 *, 0x34) = factor;
    if (status == 0 && --M2C_FIELD(self, s32 *, 0x48) == 0) {
        func_00349B2C(actor + 0x3D0, D_00711020);
        M2C_FIELD(self, s32 *, 0x48) = (s32)(D_00635484 * 36.499996f * 0.016666666f);
    }
    if (M2C_FIELD(actor, f32 *, 0x330) < 3.0f) {
        u8 *current = M2C_FIELD(self, u8 **, 0x20);
        M2C_FIELD(current, f32 *, 0x834) = 0.25f;
        factor = 0.0f;
        Vec scale = ScaleX();
        Vec v = (Vec)M2C_FIELD(current, s128 *, 0xE0);
        Vec scaled = __builtin_mips5900_vmulbc(15, v, scale, 1, v);
        u128 result = func_0047DACC((u128)scaled, factor);
        M2C_FIELD(current, u128 *, 0x220) = result;
        M2C_FIELD(current, f32 *, 0x200) = factor;
        M2C_FIELD(current, u128 *, 0x210) = result;
        M2C_FIELD(current, u128 *, 0x230) = result;
        M2C_FIELD(current, f32 *, 0x204) = factor;
        func_0034823C((Table **)(current + 0x3D0), 7);
        return (s32)func_0033E930(current, 1, 0.5f, -12.0f);
    } else {
        return func_005AD580(self);
    }
}
