#include "common.h"

s32 Sg2SepSetParam(s32, s32, s32, s32);

void Sdpr2Driver_Sg2Sep_setReverb(s32 arg0, s32 arg1) {
    Sg2SepSetParam(arg0, 0x200, arg1, 0);
}
