#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
s32 strcmp();                  /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK func_00523248();                    /* extern */
M2C_UNK func_00523374();                    /* extern */
M2C_UNK func_005235B8();                    /* extern */
extern M2C_UNK D_006EF6E0;
extern M2C_UNK D_006EF6E8;
extern M2C_UNK D_006EF6F0;

void func_005230E4(s32 arg0, s32 arg1, s32 arg2) {
    if (strcmp(arg1, &D_006EF6E0) == 0) {
        func_00523248(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_006EF6E8) == 0) {
        func_00523374(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_006EF6F0) == 0) {
        func_005235B8(arg0, arg2);
    }
}
