#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F8488();
M2C_UNK func_004037C0();
s32 func_0043FBA0();
M2C_UNK EIntr();
void *func_00403410();
s32 func_00403808();

s32 func_003FC6F8(s32 arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = func_0043FBA0();
    if (func_00403808(arg0) != 0) {
        temp_v0 = func_00403410(arg0);
        if (M2C_FIELD(temp_v0, s32 *, 0) > 0) {
            M2C_FIELD(temp_v0, s32 *, 0) = 2;
            M2C_FIELD(temp_v0, s32 *, 0xC) = -1;
            if (func_00403808(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0) {
                func_004037C0(M2C_FIELD(temp_v0, s32 *, 0x10));
                func_003F8488(M2C_FIELD(temp_v0, s32 *, 0x10), 0xFF);
                func_003F8488(M2C_FIELD(temp_v0, s32 *, 0x10), 0x41);
                func_003F8488(M2C_FIELD(temp_v0, s32 *, 0x10), 0xF7);
            }
        }
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return 0;
}
