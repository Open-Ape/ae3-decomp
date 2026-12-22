#include "common.h"

extern s32 D_0074E280[];

s32 func_004007B8(u32);

s32 func_00400848(s32 arg0)
{
    s32 *p;
    s32 r = func_004007B8(arg0);
    p = &D_0074E280[arg0];
    if (r != 0) {
        return -1;
    }
    return p[3];
}
