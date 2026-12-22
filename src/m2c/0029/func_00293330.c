#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A88C0();         /* extern */
s32 func_002A8FFC();               /* extern */
extern M2C_UNK D_006F0A88;
extern M2C_UNK D_006F0AA0;
extern M2C_UNK D_006F0AA8;
extern M2C_UNK D_006F0AB0;
extern M2C_UNK D_006F0AB8;

void func_00293330(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;

    temp_s1 = arg1 & 0xFF;
    temp_s2 = arg2 & 0xFF;
    temp_v0 = func_002A8FFC(M2C_FIELD(M2C_FIELD(arg0, void **, 8), void **, 0x114), &D_006F0A88);
    if (temp_v0 != 0) {
        func_002A88C0(temp_v0, &D_006F0AA0, temp_s1);
        func_002A88C0(temp_v0, &D_006F0AA8, temp_s1);
        func_002A88C0(temp_v0, &D_006F0AB0, temp_s2);
        func_002A88C0(temp_v0, &D_006F0AB8, temp_s2);
    }
}
