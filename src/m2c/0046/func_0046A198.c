#include "common.h"

extern s32 D_006A47F8[];

s32 func_0046A198(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        goto block_2;
    }
    return D_006A47F8[arg1];
block_2:
    return 0;
}
