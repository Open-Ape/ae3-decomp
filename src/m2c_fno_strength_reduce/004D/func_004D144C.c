/* matching device: -fno-strength-reduce preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC();
void func_0038DAC8();
void func_0038EFC8(void **, f32);

void func_004D144C(void *arg0) {
    f32 temp_f1;
    f32 var_f0;
    s32 var_s0;

    func_0038D9CC(M2C_FIELD(arg0, void ***, 0), 8);
    func_0038EFC8(M2C_FIELD(arg0, void ***, 0), M2C_FIELD(arg0, f32 *, 4));
    if (M2C_FIELD(arg0, u8 *, 0x18) == 0) {
        for (var_s0 = 0; var_s0 < 4; var_s0++) {
            u8 *entry = (u8 *)arg0 + (var_s0 << 2);
            func_0038DAC8(M2C_FIELD(arg0, void ***, 0),
                          M2C_FIELD(entry, s32 *, 8), 0xC);
        }
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 4);
    var_f0 = M2C_FIELD(*M2C_FIELD(arg0, void ***, 0), f32 *, 8) - 1.0f;
    if (!(var_f0 <= temp_f1)) {
        var_f0 = temp_f1 + 1.0f;
    }
    M2C_FIELD(arg0, f32 *, 4) = var_f0;
}
