#include "common.h"

s32 Sg2SepSetParam(s32, s32, s32, s32);

void Sdpr2Driver_Sg2Sep_setPitchRatio(s32 arg0, f32 arg1)
{
    Sg2SepSetParam(arg0, 0x40, (s32)(arg1 * 4096.0f), 0);
}
