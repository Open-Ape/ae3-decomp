#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F8488();
s32 func_0043FBA0();
M2C_UNK EIntr();
s32 func_00403118();
void *func_00403410();
s32 func_00403808();
extern M2C_UNK D_0072C4C0;

s32 func_003FC658(s32 arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = func_0043FBA0();
    func_00403118(&D_0072C4C0);
    temp_v0 = func_00403410(arg0);
    M2C_FIELD(temp_v0, s32 *, 0) = 2;
    M2C_FIELD(temp_v0, s32 *, 0xC) = -1;
    if (func_00403808(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0) {
        func_003F8488(M2C_FIELD(temp_v0, s32 *, 0x10), 0xFF);
        func_003F8488(M2C_FIELD(temp_v0, s32 *, 0x10), 0x40);
        func_003F8488(M2C_FIELD(temp_v0, s32 *, 0x10), 0xF7);
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return 0;
}
