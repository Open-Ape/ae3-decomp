#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
void *func_002A7C5C();
void ScreenLauncherEntity_construct();
extern M2C_UNK D_0071D2C8;
extern M2C_UNK D_0071D608;
extern M2C_UNK func_00389668;

void *func_00387C60(s32 arg0, s32 arg1) {
    s128 sp[2];
    void *temp_s0;

    temp_s0 = _Znwj(0x120);
    sp[0] = 0;
    sp[1] = 0;
    ScreenLauncherEntity_construct(temp_s0, arg0, arg1, func_002A7C5C(&D_0071D2C8, &D_0071D608, &func_00389668, 1), 0, sp);
    return temp_s0;
}
