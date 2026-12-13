#include "common.h"
#include "m2c_macros.h"

void **_Znwj(M2C_UNK);                              /* extern */
M2C_UNK func_0027DB7C();                     /* extern */
M2C_UNK func_0027DC64();                     /* extern */
M2C_UNK func_0027DCF0();                     /* extern */
M2C_UNK func_0027DD50();                     /* extern */
M2C_UNK func_0027DE14();                     /* extern */

void func_002812E0(void *arg0, u32 arg1) {
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_v0;
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_4;
    void **temp_v0_5;
    void **var_s0;

    switch (arg1) {
    case 0:
        temp_a0 = M2C_FIELD(arg0, void ***, 0x48);
        if (temp_a0 != NULL) {
            M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
        }
        temp_v0 = _Znwj(0x80);
        var_s0 = temp_v0;
        func_0027DB7C(temp_v0);
block_5:
        M2C_FIELD(arg0, void ***, 0x48) = var_s0;
        break;
    case 1:
        temp_a0_2 = M2C_FIELD(arg0, void ***, 0x48);
        if (temp_a0_2 != NULL) {
            M2C_FIELD(*temp_a0_2, void (**)(void **), 4)(temp_a0_2);
        }
        temp_v0_2 = _Znwj(0x50);
        var_s0 = temp_v0_2;
        func_0027DC64(temp_v0_2);
        goto block_5;
    case 2:
        temp_a0_3 = M2C_FIELD(arg0, void ***, 0x48);
        if (temp_a0_3 != NULL) {
            M2C_FIELD(*temp_a0_3, void (**)(void **), 4)(temp_a0_3);
        }
        temp_v0_3 = _Znwj(0x20);
        var_s0 = temp_v0_3;
        func_0027DD50(temp_v0_3);
        goto block_5;
    case 3:
        temp_a0_4 = M2C_FIELD(arg0, void ***, 0x48);
        if (temp_a0_4 != NULL) {
            M2C_FIELD(*temp_a0_4, void (**)(void **), 4)(temp_a0_4);
        }
        temp_v0_4 = _Znwj(0x120);
        var_s0 = temp_v0_4;
        func_0027DCF0(temp_v0_4);
        goto block_5;
    case 4:
        temp_a0_5 = M2C_FIELD(arg0, void ***, 0x48);
        if (temp_a0_5 != NULL) {
            M2C_FIELD(*temp_a0_5, void (**)(void **), 4)(temp_a0_5);
        }
        temp_v0_5 = _Znwj(0x80);
        var_s0 = temp_v0_5;
        func_0027DE14(temp_v0_5);
        goto block_5;
    }
}
