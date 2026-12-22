#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_00103F8C();                 /* extern */
M2C_UNK func_00107FC0();                         /* extern */
M2C_UNK func_0010CD9C();                      /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_00275BC4();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_0045F67C(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    s32 temp_a0_2;
    s32 var_s0;
    void *temp_a0;

    func_00103DD8(arg0);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x194);
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x194) = NULL;
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x198);
    if (temp_s0_2 != NULL) {
        func_00275BC4(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x198) = NULL;
    var_s0 = 0;
    func_00103F8C(arg0, M2C_FIELD(arg0, s32 *, 0x1A0));
    M2C_FIELD(arg0, s32 *, 0x1A0) = 0;
    do {
        temp_a0 = arg0 + (var_s0 * 0xE0);
        var_s0 += 1;
        func_0010CD9C(temp_a0 + 0x1B0);
    } while (var_s0 < 4);
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x190);
    if (temp_a0_2 != 0) {
        func_00107FC0(temp_a0_2);
        M2C_FIELD(arg0, s32 *, 0x190) = 0;
    }
    func_0010CD9C(arg0 + 0x530);
}
