/* matching device: -fno-optimize-sibling-calls preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
void func_0026B278(s32, s32, s32, s128);
s32 func_0027E470(void *, void *);

void func_0027E648(void *arg0, void *arg1) {
    s32 temp_v0 = func_0027E470(arg0, arg1);
    if (temp_v0 != 0) {
        v4sf a, b, v, whole, integer, frac, scaled;
        a = M2C_FIELD(arg0, v4sf *, 0x80);
        b = M2C_FIELD(arg0, v4sf *, 0x90);
        v = __builtin_mips5900_vadd(15, a, b, v);
        integer = __builtin_mips5900_vftoi0(15, v, integer);
        whole = __builtin_mips5900_vitof0(15, integer, whole);
        frac = __builtin_mips5900_vsub(15, v, whole, frac);
        M2C_FIELD(arg0, v4sf *, 0x80) = frac;
        scaled = __builtin_mips5900_vmulf(15, frac, 6.28318548f, scaled);
        func_0026B278(temp_v0, (s32)arg0 + 0x60, M2C_FIELD(arg0, s32 *, 0xA0), (s128)scaled);
    }
}
