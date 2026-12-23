#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002082CC(void *, void *);
M2C_UNK func_002C6108(void *);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006FAF00;
extern M2C_UNK D_006FAF08;

void func_002C8118(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    func_002C6108(arg0);
    if (!(M2C_FIELD(arg0, s32 *, 0x290) & 0xF)) {
        M2C_FIELD(arg0, s32 *, 0x280) = (s32) (M2C_FIELD(arg0, s32 *, 0x280) | 0x80000000);
        Octaword_fromText(workspace + 0x20, &D_006FAF00);
        Octaword_fromText(workspace, &D_006FAF08);
        func_002082CC(workspace + 0x20, workspace);
    }
}
