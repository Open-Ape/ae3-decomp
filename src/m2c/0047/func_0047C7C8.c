#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_0010D040();                      /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_00275BC4();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_0047C7C8(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    s32 var_s0;
    void *temp_a0;

    func_00103DD8(arg0);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x124);
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x124) = NULL;
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x128);
    if (temp_s0_2 != NULL) {
        func_00275BC4(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x128) = NULL;
    var_s0 = 0;
    func_0010D040(arg0 + 0x1D0);
    do {
        temp_a0 = arg0 + (var_s0 * 0xE0);
        var_s0 += 1;
        func_0010D040(temp_a0 + 0x2B0);
    } while (var_s0 < 4);
}
