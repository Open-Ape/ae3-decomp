#include "common.h"
#include "m2c_macros.h"

s32 func_00252B3C();    /* extern */
s32 func_00252C18();                             /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0029AD68();             /* extern */
void *func_0029B8F8();                           /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
extern M2C_UNK D_006F1708;

void func_0052C494(void *arg0) {
    M2C_UNK var_a1;
    s32 temp_t6;
    s32 temp_v0;

    temp_t6 = M2C_FIELD(func_0029B8F8(arg0 + 0x1B0), s32 *, 0xC);
    var_a1 = 3;
    M2C_FIELD(arg0, s32 *, 0x1F4) = temp_t6;
    if (temp_t6 != 4) {
        var_a1 = ((temp_t6 ^ 5) != 0) ? 0 : 2;
    }
    func_0029AD68(arg0, var_a1);
    temp_v0 = func_00252E1C();
    M2C_FIELD(arg0, s32 *, 0x1F0) = func_00252B3C(temp_v0, &D_006F1708, func_00252C18(temp_v0), 0);
    M2C_FIELD(arg0, s32 *, 0x1FC) = -1;
}
