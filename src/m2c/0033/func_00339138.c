#include "common.h"
#include "m2c_macros.h"

s32 func_00323B0C();                             /* extern */
s32 func_003391EC();                                /* extern */
s32 func_003439A0();                 /* extern */
M2C_UNK func_00344798();                      /* extern */
M2C_UNK func_0059FCB0();                         /* extern */
extern s32 D_00697214;

s32 func_00339138(void *arg0) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s3;
    void *temp_s0;

    temp_s2 = D_00697214;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if ((temp_s2 != 0) && (M2C_FIELD(temp_s0, s32 *, 0x840) != 1)) {
        var_s3 = 0;
        if (func_003391EC() == 0) {
            if (func_00323B0C(M2C_FIELD(arg0, s32 *, 0x38)) != 0) {
                var_s3 = func_003439A0(temp_s0, 4) != 0;
            }
        }
        temp_v0 = func_003439A0(temp_s0, 0x15);
        if ((var_s3 != 0) || (temp_v0 != 0)) {
            func_00344798(temp_s0);
            func_0059FCB0(temp_s2);
        }
    }
    return 0;
}
