#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E8380();                   /* extern */
M2C_UNK func_00252B8C();                 /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK strncat();  /* extern */
M2C_UNK strncpy();        /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
extern M2C_UNK D_006EE620;
extern M2C_UNK D_006EE628;
extern M2C_UNK D_006EE688;

void func_005210E0(s32 arg0) {
    u8 sp[0x80];
    M2C_UNK *temp_s2;
    s32 temp_s3;

    temp_s2 = arg0 + 0x40;
    temp_s3 = func_00252E1C();
    strncpy(sp, arg0, 0x80);
    strncat(sp, &D_006EE620, 0x80);
    strncat(sp, temp_s2, 0x80);
    strncat(sp, &D_006EE688, 0x80);
    func_00252B8C(temp_s3, sp);
    func_001E8380(temp_s2);
    strncpy(sp, arg0, 0x80);
    strncat(sp, &D_006EE620, 0x80);
    strncat(sp, temp_s2, 0x80);
    strncat(sp, &D_006EE628, 0x80);
    func_00252B8C(temp_s3, sp);
}
