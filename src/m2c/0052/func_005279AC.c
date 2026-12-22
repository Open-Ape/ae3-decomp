#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B4490();                  /* extern */
M2C_UNK func_002B5700();                      /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK func_00527EA8();                            /* extern */
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006AFC00;

void func_005279AC(void *arg0) {
    M2C_UNK **temp_s1;
    M2C_UNK **temp_s2;
    M2C_UNK **temp_s3;
    M2C_UNK **temp_s4;

    temp_s1 = arg0 + 0x148;
    temp_s2 = arg0 + 0xE8;
    temp_s3 = arg0 + 0x88;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFC00;
    temp_s4 = arg0 + 0x28;
    if (M2C_FIELD(arg0, s32 *, 8) >= 0) {
        func_00527EA8(arg0);
    }
    func_002B5700(arg0 + 0x1B0);
    func_002B4490(temp_s1);
    func_0038D4FC(temp_s1);
    func_002B4490(temp_s2);
    func_0038D4FC(temp_s2);
    func_002B4490(temp_s3);
    func_0038D4FC(temp_s3);
    func_002B4490(temp_s4);
    func_0038D4FC(temp_s4);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE568;
}
