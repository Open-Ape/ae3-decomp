#include "common.h"
#include "m2c_macros.h"

void LuaTable_construct(void *, s32);
void LuaTable_destruct(void *);
M2C_UNK LuaTable_getName(void *, void *, void *, void *);
M2C_UNK ScreenLauncherEntity_create(void *, void *, void *, void *);
extern M2C_UNK D_006E0AB8;
extern M2C_UNK D_006E1280;
extern M2C_UNK D_006E34B8;
extern M2C_UNK D_006E34C0;
M2C_UNK warpGateLauncher_create(s128 *, s128 *, s128 *);
M2C_UNK tutorialExit_create(s128 *, s128 *);

s32 script_createFeatureLauncher(s32 arg0, s32 arg1) {
    s128 workspace[11];

    LuaTable_construct(workspace, arg1);
    workspace[3] = 0;
    workspace[4] = 0;
    LuaTable_getName(&workspace[1], workspace, &D_006E0AB8, &workspace[3]);
    workspace[5] = 0;
    workspace[6] = 0;
    LuaTable_getName(&workspace[3], workspace, &D_006E1280, &workspace[5]);
    workspace[7] = 0;
    workspace[8] = 0;
    LuaTable_getName(&workspace[5], workspace, &D_006E34B8, &workspace[7]);
    workspace[9] = 0;
    workspace[10] = 0;
    LuaTable_getName(&workspace[7], workspace, &D_006E34C0, &workspace[9]);
    ScreenLauncherEntity_create(&workspace[1], &workspace[3], &workspace[5], &workspace[7]);
    LuaTable_destruct(workspace);
    return 0;
}

s32 script_createWarpGateLauncher(s32 arg0, s32 arg1) {
    s128 workspace[9];

    LuaTable_construct(workspace, arg1);
    workspace[3] = 0;
    workspace[4] = 0;
    LuaTable_getName(&workspace[1], workspace, &D_006E0AB8, &workspace[3]);
    workspace[5] = 0;
    workspace[6] = 0;
    LuaTable_getName(&workspace[3], workspace, &D_006E1280, &workspace[5]);
    workspace[7] = 0;
    workspace[8] = 0;
    LuaTable_getName(&workspace[5], workspace, &D_006E34C0, &workspace[7]);
    warpGateLauncher_create(&workspace[1], &workspace[3], &workspace[5]);
    LuaTable_destruct(workspace);
    return 0;
}

s32 script_createTutorialExit(s32 arg0, s32 arg1) {
    s128 workspace[7];

    LuaTable_construct(workspace, arg1);
    workspace[3] = 0;
    workspace[4] = 0;
    LuaTable_getName(&workspace[1], workspace, &D_006E0AB8, &workspace[3]);
    workspace[5] = 0;
    workspace[6] = 0;
    LuaTable_getName(&workspace[3], workspace, &D_006E1280, &workspace[5]);
    tutorialExit_create(&workspace[1], &workspace[3]);
    LuaTable_destruct(workspace);
    return 0;
}
