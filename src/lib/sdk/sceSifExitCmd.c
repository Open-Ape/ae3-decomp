#include "common.h"

s32 DisableDmac(s32);
s32 RemoveDmacHandler(s32, s32);
extern s32 D_0076A514;
extern s32 D_006A1790;

void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5, D_0076A514);
    D_006A1790 = 0;
}
