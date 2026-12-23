#include "common.h"
#include "m2c_macros.h"

void *func_002C37F0(void *, void *, f32);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006FA078;
extern M2C_UNK D_006FA088;

void func_002C3878(s32 arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    Octaword_fromText(workspace + 0x20, &D_006FA078);
    Octaword_fromText(workspace, &D_006FA088);
    func_002C37F0(workspace + 0x20, workspace, (f32) arg0);
}
