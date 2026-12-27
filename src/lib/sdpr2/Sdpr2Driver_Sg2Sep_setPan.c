#include "common.h"

s32 Sg2SepSetParam(s32, s32, s32, s32);

void Sdpr2Driver_Sg2Sep_setPan(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Sg2SepSetParam(arg0, 0x400, arg1, arg2);
    Sg2SepSetParam(arg0, 0x80, arg3, arg4);
}
