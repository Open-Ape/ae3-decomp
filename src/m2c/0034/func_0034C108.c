#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031B5E8();                         /* extern */
M2C_UNK func_00331BC4();                /* extern */
M2C_UNK func_00336C38();            /* extern */
M2C_UNK func_00339514();                    /* extern */
s32 func_0033F318();                /* extern */
M2C_UNK func_00341118(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_00344728();                  /* extern */
M2C_UNK func_00344760();                  /* extern */
s32 func_003447B0();                             /* extern */
M2C_UNK func_00344BF0();                    /* extern */
s32 func_003509A0();                                /* extern */
M2C_UNK func_005A3CCC();      /* extern */
M2C_UNK func_005AFFB4(s32, void *, s32, M2C_UNK *, s32, s128, f32); /* extern */
extern s32 D_00697238;
extern M2C_UNK D_006B32E0;
extern M2C_UNK D_006B32F0;
extern M2C_UNK D_006B3300;
extern M2C_UNK D_006B38B8;

void func_0034C108(void *arg0, s32 arg1) {
    s32 temp_t6;
    s32 var_t5;
    void **var_a0;

    var_t5 = 0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t6 > 0) {
        var_a0 = M2C_FIELD(arg0, void ***, 4);
        do {
            var_t5 += 1;
            M2C_FIELD(*var_a0, s32 *, 0x7C) = arg1;
            var_a0++;
        } while (var_t5 < temp_t6);
    }
}
