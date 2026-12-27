#include "common.h"

s32 (*D_0072C610)(void *, s32, s32, s32);

void Sg2ExSt_setCallback(s32 (*arg0)(void *, s32, s32, s32)) {
    D_0072C610 = arg0;
}
