#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
s32 MessagePipe_take(s32, void *);
M2C_UNK func_0037E1F4(s32, void *, s32);
extern M2C_UNK D_00719488;
extern M2C_UNK D_00719490;
extern M2C_UNK D_00719498;

s32 func_0037C6C0(s32 arg0, s32 arg1) {
    u8 workspace[0x40] __attribute__((aligned(16)));
    s32 var_v0;

    Octaword_fromText(workspace, &D_00719488);
    if (MessagePipe_take(arg0, workspace) != 0) {
        Octaword_fromText(workspace + 0x20, &D_00719490);
        func_0037E1F4(arg0, workspace + 0x20, arg1);
        Octaword_fromText(workspace + 0x20, &D_00719498);
        func_0037E1F4(arg0, workspace + 0x20, arg1 + 0x10);
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
