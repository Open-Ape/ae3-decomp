/* matching device: -fno-optimize-sibling-calls preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
extern u8 D_0071DF60[];
/* The empty callback still receives the object and label in a0 and a1. */
void func_0038A424(void *, const void *);

void func_0038A5E8(void *arg0, s128 target, f32 time) {
    v4sf delta;
    f32 factor = 1.0f / time;
    M2C_FIELD(arg0, _Bool *, 0xE0) = 1;
    M2C_FIELD(arg0, s128 *, 0x60) = target;
    delta = __builtin_mips5900_vsub(15, (v4sf)target, M2C_FIELD(arg0, v4sf *, 0x80), delta);
    M2C_FIELD(arg0, v4sf *, 0x70) = __builtin_mips5900_vmulf(15, delta, factor, delta);
    func_0038A424(arg0, D_0071DF60);
}
