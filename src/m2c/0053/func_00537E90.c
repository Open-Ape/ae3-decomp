#include "common.h"
#include "m2c_macros.h"

void func_0038D2DC(void *, s32);
void func_0038DA5C(void *, s32);
void *_Znwj(M2C_UNK);                               /* extern */
M2C_UNK func_0038D610(void *, M2C_UNK);             /* extern */
s32 func_0038FCC4(void *, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
extern void *D_006A3320;
extern M2C_UNK D_006F3938;
extern M2C_UNK D_006F3940;
extern M2C_UNK D_006F3C88;

void func_00537E90(void **arg0) {
    s32 var_s4;
    void **var_s1;
    void *temp_v0;

    var_s1 = arg0;
    var_s4 = 4;
    do {
        temp_v0 = _Znwj(0x1C);
        *var_s1 = temp_v0;
        M2C_FIELD(temp_v0, s32 *, 0) = 0;
        M2C_FIELD(temp_v0, s32 *, 8) = 0;
        M2C_FIELD(temp_v0, s32 *, 4) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
        if (D_006A3320 == NULL) {
            D_006A3320 = _Znwj(1);
        }
        var_s4 -= 1;
        func_0038D2DC(temp_v0, func_0038FCC4(D_006A3320, &D_006F3C88, &D_006F3938, &D_006F3940));
        func_0038D610(temp_v0, 6);
        func_0038DA5C(*var_s1, 0xC);
        var_s1++;
    } while (var_s4 >= 0);
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
}
