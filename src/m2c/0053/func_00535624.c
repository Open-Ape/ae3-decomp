#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027F834();                 /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                  /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A3D0(s32, void *, M2C_UNK (***)(M2C_UNK), M2C_UNK); /* extern */
s32 func_0031A9D8();                        /* extern */
M2C_UNK func_0031A9EC(M2C_UNK (***)(M2C_UNK), s32, s32); /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK func_0042BDA0(void *, M2C_UNK, M2C_UNK *, M2C_UNK (***)(M2C_UNK)); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
extern M2C_UNK D_006F2D20;
extern M2C_UNK D_006F2D58;
extern M2C_UNK D_006F2D70;
extern M2C_UNK D_0073FE20;

void func_00535624(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    M2C_UNK (***temp_v0)(M2C_UNK);

    if ((M2C_FIELD(arg0, u8 *, 0x24) == 0) && (M2C_FIELD(arg0, M2C_UNK (****)(M2C_UNK), 0x28) == NULL)) {
        temp_v0 = func_0036EDAC(func_0031A9D8(arg1, arg2), &D_006F2D58, &D_006F2D20);
        M2C_FIELD(arg0, M2C_UNK (****)(M2C_UNK), 0x28) = temp_v0;
        func_0031A9EC(temp_v0, arg1, arg2);
        func_0042BDA0(sp, 0x20, &D_006F2D70, M2C_FIELD(arg0, M2C_UNK (****)(M2C_UNK), 0x28));
        M2C_FIELD(arg0, s32 *, 0x2C) = func_0028A3D0(func_0028A31C(), sp, M2C_FIELD(arg0, M2C_UNK (****)(M2C_UNK), 0x28), 0);
        func_0027F834(func_0028197C(func_00281870(), &D_0073FE20), arg0 + 0x30);
        M2C_FIELD(arg0, u8 *, 0x24) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0;
        M2C_FIELD(arg0, s32 *, 0x40) = 0;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x80000000;
        M2C_FIELD(arg0, s32 *, 0x44) = 0;
        M2C_FIELD(arg0, u8 *, 0x48) = 0;
        M2C_FIELD(arg0, s32 *, 0x38) = 0;
    }
}
