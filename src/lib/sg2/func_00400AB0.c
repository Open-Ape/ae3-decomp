#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003FD9B8();
s32 func_00400900();
s32 func_0043FBA0();
M2C_UNK EIntr();
u32 func_00400890();
s32 *func_00400920();
extern s32 D_0074E280[];

void func_00400AB0(s32 arg0) {
    s32 *temp_s1;
    s32 temp_s2;

    temp_s1 = func_00400920(arg0);
    if (func_00400900(arg0) == 0) {
        return;
    }
    temp_s2 = func_0043FBA0();
    if (M2C_FIELD(temp_s1, s32 *, 4) > 0) {
        M2C_FIELD(temp_s1, s32 *, 4) = 0;
        func_003FD9B8(func_00400890(arg0));
        { s32 *p = &D_0074E280[func_00400890(arg0)]; p[3] = -1; }
    }
    if (temp_s2 != 0) {
        EIntr();
    }
}
