#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00266A80(void *, void *, f32);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006EC9D0;
extern M2C_UNK D_006EC9E0;

void func_00266D98(s32 *arg0, s32 *arg1, f32 fparg0) {
    u8 workspace[0x80] __attribute__((aligned(16)));

    *arg0 = 0;
    *arg1 = 0;
    Octaword_fromText(workspace + 0x20, &D_006EC9D0);
    func_00266A80(workspace + 0x20, arg0, fparg0);
    Octaword_fromText(workspace + 0x60, &D_006EC9E0);
    func_00266A80(workspace + 0x60, arg1, fparg0);
}
