#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004037C0();                         /* extern */
M2C_UNK func_00403930();                         /* extern */
s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
extern s32 D_0074FDC0[];

void func_004036E0(s32 arg0) {
    s32 temp_s1;
    u32 temp_s0;

    func_004030E8();
    func_004037C0(arg0);
    temp_s0 = arg0 & 0x3FF;
    temp_s1 = func_0043FBA0();
    func_00403930(D_0074FDC0[temp_s0 + 0x202]);
    func_00403338(temp_s0);
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
}
