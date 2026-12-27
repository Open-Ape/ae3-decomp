#include "common.h"

s32 Sg2ExSt_applyVolumes(void *arg0);

s32 D_0072C60C;

void Sg2ExSt_setOutputMode(void *arg0, s32 arg1) {
    D_0072C60C = arg1;
    if (arg0 != NULL) {
        Sg2ExSt_applyVolumes(arg0);
    }
}
