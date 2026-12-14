#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();        /* extern */
M2C_UNK func_0010AD6C();             /* extern */
M2C_UNK func_0010CD9C();                      /* extern */
s32 func_00451C14(void *arg0);                      /* static */
/*
Decompilation failure in function func_00485D64:
Cannot find jtbl target jtbl_label_00485DC8
*/

void func_0046456C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) != 0xD) {
        func_001043E8(arg0, 0xC, 1);
        M2C_FIELD(arg0, s32 *, 0x2A78) = 0;
        M2C_FIELD(arg0, f32 *, 0x2A74) = 1.0f;
        func_0010AD6C(arg0 + 0x150, 1);
    }
    func_0010CD9C(arg0 + 0x500);
    func_0010CD9C(arg0 + 0x5E0);
    func_0010CD9C(arg0 + 0x6C0);
    func_0010CD9C(arg0 + 0x21C0);
    func_0010CD9C(arg0 + 0x2240);
    func_0010CD9C(arg0 + 0x22C0);
    func_0010CD9C(arg0 + 0x2340);
    func_0010CD9C(arg0 + 0x23C0);
}

