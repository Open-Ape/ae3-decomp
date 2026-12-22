#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015E554();                         /* extern */
M2C_UNK func_0015EE60();                         /* extern */
s32 func_0015FE90();                       /* extern */
M2C_UNK func_0035AB88();        /* extern */
void *func_0041B800();                       /* extern */
M2C_UNK func_0049CEC8();              /* extern */
extern M2C_UNK D_006CD608;
extern M2C_UNK D_006CD610;

void func_0015F49C(void *arg0, s32 arg1) {
    u8 sp[0x10];
    s32 temp_v0;
    void *temp_v0_2;

    func_0035AB88(arg0, &D_006CD608);
    func_0015E554(arg0 + 0x20);
    func_0015EE60(arg0 + 0x40);
    temp_v0 = func_0015FE90(&D_006CD610);
    M2C_FIELD(arg0, s32 *, 0xF4) = arg1;
    M2C_FIELD(arg0, s32 *, 0xF0) = temp_v0;
    temp_v0_2 = func_0041B800(4);
    func_0049CEC8(temp_v0_2, sp);
    M2C_FIELD(arg0, void **, 0xF8) = temp_v0_2;
}
