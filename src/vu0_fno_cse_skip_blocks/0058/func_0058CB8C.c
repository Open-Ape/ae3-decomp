/* matching device: -fno-cse-skip-blocks preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: VU0 constant vector. */
register v4sf unit asm("vf0");
u128 func_0047DACC(u128, f32);
void func_00355A50(s32, u128, f32);
s32 func_0058CC54(void *);
void func_0058D0AC(void *);
s32 func_00344E14(u8 *);
void *func_0033CD88(void *, s32);

s32 func_0058CB8C(void *arg0) {
    f32 var_f12;
    s32 temp_s0;
    u8 *temp_s0_2;
    s32 var_v0;

    v4sf zero, v, d;
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20) + 0xE0;
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    v = M2C_FIELD(arg0, v4sf *, 0x40);
    d = __builtin_mips5900_vsub(15, zero, v, d);
    u128 dir = func_0047DACC((u128)d, 0.0f);
    var_f12 = 10.471973f;
    if (M2C_FIELD(arg0, s32 *, 0x58) != 1) {
        var_f12 = 8.377579f;
    }
    func_00355A50(temp_s0, dir, var_f12);
    if (M2C_FIELD(arg0, s32 *, 0x58) == 1) {
        var_v0 = func_0058CC54(arg0);
    } else {
        temp_s0_2 = M2C_FIELD(arg0, u8 **, 0x20);
        func_0058D0AC(arg0);
        if (func_00344E14(temp_s0_2) != 0) {
            var_v0 = (s32)func_0033CD88(temp_s0_2, 8);
        } else {
            var_v0 = 0;
        }
    }
    return var_v0;
}
