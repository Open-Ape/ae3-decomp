#include "common.h"

s32 Sg2SepSetParam(s32, s32, s32, s32);
extern s32 D_0069DB90[];

void Sdpr2Driver_Sg2Sep_setCore(s32 arg0, s32 arg1)
{
    Sg2SepSetParam(arg0, 0x100, D_0069DB90[arg1], 0);
}
