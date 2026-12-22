#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252BE0();              /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
extern M2C_UNK D_006F0A18;
extern M2C_UNK D_006F1108;
extern M2C_UNK D_006F1128;
extern M2C_UNK D_006F1708;
extern M2C_UNK D_006F1740;
extern M2C_UNK D_006F1768;

void func_0052C728(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_00252E1C();
    func_00252BE0(temp_v0, &D_006F0A18);
    func_00252BE0(temp_v0, &D_006F1708);
    func_00252BE0(temp_v0, &D_006F1128);
    func_00252BE0(temp_v0, &D_006F1108);
    if (M2C_FIELD(arg0, s32 *, 0x8C) == 3) {
        func_00252BE0(temp_v0, &D_006F1740);
    }
    if (M2C_FIELD(arg0, s32 *, 0x8C) != 2) {
        return;
    }
    func_00252BE0(temp_v0, &D_006F1768);
}
