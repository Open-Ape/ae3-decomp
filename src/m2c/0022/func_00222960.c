#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A88C0();         /* extern */
s32 func_002A8FFC();                  /* extern */
extern M2C_UNK D_006E4FF8;
extern M2C_UNK D_006E5008;
extern M2C_UNK D_006E5018;
extern M2C_UNK D_006E5028;
extern M2C_UNK D_006E5038;

void func_00222960(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;

    temp_s1 = arg1 & 0xFF;
    temp_s2 = arg2 & 0xFF;
    temp_v0 = func_002A8FFC(arg0 + 0xC, &D_006E4FF8);
    if (temp_v0 != 0) {
        func_002A88C0(temp_v0, &D_006E5008, temp_s1);
        func_002A88C0(temp_v0, &D_006E5018, temp_s1);
        func_002A88C0(temp_v0, &D_006E5028, temp_s2);
        func_002A88C0(temp_v0, &D_006E5038, temp_s2);
    }
}
