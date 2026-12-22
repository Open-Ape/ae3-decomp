#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252CBC();               /* extern */
void *func_00252CD8();                   /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0026E704();                 /* extern */
M2C_UNK func_0026E7D8();                      /* extern */
M2C_UNK func_0026EA7C();                      /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */

void func_00535508(void *arg0) {
    u8 sp[0x10];
    s32 temp_a0;
    s32 temp_v0;

    if ((M2C_FIELD(arg0, s32 *, 8) >= 0) && (M2C_FIELD(arg0, s32 *, 0xC) >= 0)) {
        temp_v0 = func_00252E1C();
        temp_a0 = temp_v0;
        if (M2C_FIELD(arg0, s32 *, 0x10) >= 0) {
            func_0026E704(sp, func_00252CD8(temp_a0, M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC)));
            func_0026EA7C(sp);
            M2C_FIELD(arg0, s32 *, 0x10) = -1;
            func_0026E7D8(sp);
        }
        func_00252CBC(temp_v0, M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC));
        M2C_FIELD(arg0, s32 *, 0xC) = -1;
    }
}
