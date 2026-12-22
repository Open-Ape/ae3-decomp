#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016525C();             /* extern */
M2C_UNK func_0031C378();                         /* extern */
M2C_UNK func_00334A80();                            /* extern */
M2C_UNK func_00334B20();                            /* extern */
M2C_UNK func_0033A950();                    /* extern */
extern s32 D_00697CF8;

void func_0059A98C(void *arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 & 0xFF;
    func_0033A950(M2C_FIELD(arg0, s32 *, 4), temp_s0);
    if (temp_s0 == 0) {
        M2C_FIELD(arg0, s32 *, 0x84) = 0;
        M2C_FIELD(arg0, s32 *, 0x88) = 0;
        M2C_FIELD(arg0, s32 *, 0xC4) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), void (**)(void *), 4)(arg0 + 0xC0);
        func_00334A80();
        func_00334B20();
        func_0016525C(arg0 + 0x104, 1);
        func_0031C378(D_00697CF8);
    }
}
