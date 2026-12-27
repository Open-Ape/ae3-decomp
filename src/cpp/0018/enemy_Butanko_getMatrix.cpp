#include "common.h"
#include "name_compare.h"
#include "placeholder.h"

extern s128 D_006D0DE0;

/* Gives out the matrix called target0, at which others aim; returns 0 for every other name. */
extern "C" s32 enemy_Butanko_getMatrix(u8 *arg0, s32 arg1, s32 arg2, s128 arg3, u8 *arg4) {
    if (sameName(arg3, D_006D0DE0)) {
        FIELD(arg4, s128, 0) = (s128) FIELD(arg0, s128, 0x30);
        FIELD(arg4, s128, 0x10) = (s128) FIELD(arg0, s128, 0x40);
        FIELD(arg4, s128, 0x20) = (s128) FIELD(arg0, s128, 0x50);
        FIELD(arg4, s128, 0x30) = (s128) FIELD(arg0, s128, 0x60);
        return 1;
    }
    return 0;
}
