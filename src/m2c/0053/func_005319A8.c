#include "common.h"
#include "m2c_macros.h"

s32 func_00101460();                 /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK memcpy();         /* extern */
M2C_UNK memset();    /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */

s32 func_005319A8(void *arg0, void *arg1, s32 arg2) {
    s32 var_v0;
    void *temp_s2;

    M2C_FIELD(arg0, s32 *, 4) = 0x334753;
    temp_s2 = arg0 + 0x10;
    memset(temp_s2, 0, 0x27F0);
    var_v0 = 0;
    if (arg1 != NULL) {
        if (arg2 < 0x27F1) {
            M2C_FIELD(arg0, s32 *, 0xC) = arg2;
            M2C_FIELD(arg0, s32 *, 8) = 1;
            memcpy(temp_s2, arg1, arg2);
            goto block_3;
        }
    } else {
        M2C_FIELD(arg0, s32 *, 8) = 0;
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
block_3:
        M2C_FIELD(arg0, s32 *, 0) = func_00101460(arg0 + 4, 0x27FC);
        var_v0 = 1;
    }
    return var_v0;
}
