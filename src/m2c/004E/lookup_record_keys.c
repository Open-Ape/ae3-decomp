#include "common.h"
#include "m2c_macros.h"

void func_00255F4C(void *, s32);
void func_00255F64(void *);
M2C_UNK func_00255F6C(void *, void *, void *, void *);
M2C_UNK func_003874E4(void *, void *, void *, void *);
extern M2C_UNK D_006E0AB8;
extern M2C_UNK D_006E1280;
extern M2C_UNK D_006E34B8;
extern M2C_UNK D_006E34C0;
M2C_UNK func_00387BF0(s128 *, s128 *, s128 *);
M2C_UNK func_00387C60(s128 *, s128 *);

s32 script_createFeatureLauncher(s32 arg0, s32 arg1) {
    s128 workspace[11];

    func_00255F4C(workspace, arg1);
    workspace[3] = 0;
    workspace[4] = 0;
    func_00255F6C(&workspace[1], workspace, &D_006E0AB8, &workspace[3]);
    workspace[5] = 0;
    workspace[6] = 0;
    func_00255F6C(&workspace[3], workspace, &D_006E1280, &workspace[5]);
    workspace[7] = 0;
    workspace[8] = 0;
    func_00255F6C(&workspace[5], workspace, &D_006E34B8, &workspace[7]);
    workspace[9] = 0;
    workspace[10] = 0;
    func_00255F6C(&workspace[7], workspace, &D_006E34C0, &workspace[9]);
    func_003874E4(&workspace[1], &workspace[3], &workspace[5], &workspace[7]);
    func_00255F64(workspace);
    return 0;
}

s32 script_createWarpGateLauncher(s32 arg0, s32 arg1) {
    s128 workspace[9];

    func_00255F4C(workspace, arg1);
    workspace[3] = 0;
    workspace[4] = 0;
    func_00255F6C(&workspace[1], workspace, &D_006E0AB8, &workspace[3]);
    workspace[5] = 0;
    workspace[6] = 0;
    func_00255F6C(&workspace[3], workspace, &D_006E1280, &workspace[5]);
    workspace[7] = 0;
    workspace[8] = 0;
    func_00255F6C(&workspace[5], workspace, &D_006E34C0, &workspace[7]);
    func_00387BF0(&workspace[1], &workspace[3], &workspace[5]);
    func_00255F64(workspace);
    return 0;
}

s32 script_createTutorialExit(s32 arg0, s32 arg1) {
    s128 workspace[7];

    func_00255F4C(workspace, arg1);
    workspace[3] = 0;
    workspace[4] = 0;
    func_00255F6C(&workspace[1], workspace, &D_006E0AB8, &workspace[3]);
    workspace[5] = 0;
    workspace[6] = 0;
    func_00255F6C(&workspace[3], workspace, &D_006E1280, &workspace[5]);
    func_00387C60(&workspace[1], &workspace[3]);
    func_00255F64(workspace);
    return 0;
}
