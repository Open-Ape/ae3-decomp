#include "common.h"

extern s32 D_00746E2C;
s32 Sg2Sep_pause(s32, s32);
s32 Sg2Sep_resume(s32, s32);

void Sdpr2Driver_Sg2Sep_setPaused(s32 arg0, s32 arg1) {
    if (arg1 == 1) {
        Sg2Sep_pause(arg0, D_00746E2C);
    } else {
        Sg2Sep_resume(arg0, arg1);
    }
}
