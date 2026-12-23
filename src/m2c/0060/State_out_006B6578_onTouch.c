#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK func_003781D0();
s32 func_0037A8AC();
M2C_UNK **func_0041B800();
extern M2C_UNK State_in_006B6860_vtable;
extern M2C_UNK D_0071B360;

void State_out_006B6578_onTouch(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    M2C_UNK **temp_s0;

    if (func_0037A8AC(arg1) != 0) {
        temp_s0 = func_0041B800(0x40);
        Octaword_fromText(sp, &D_0071B360);
        EntityState_construct_base(temp_s0, sp);
        *temp_s0 = &State_in_006B6860_vtable;
        func_003781D0(arg0, temp_s0);
    }
}
