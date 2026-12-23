#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
M2C_UNK func_00165578(void *, void *, s128);
extern M2C_UNK D_00720028;

void func_003A6A98(s32 arg0, s128 arg1) {
    u8 workspace[0x30] __attribute__((aligned(16)));

    Octaword_fromText(workspace + 0x10, &D_00720028);
    func_00165578(workspace, workspace + 0x10, arg1);
}
