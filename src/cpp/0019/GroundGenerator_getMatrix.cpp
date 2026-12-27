#include "common.h"
#include "name_compare.h"
#include "placeholder.h"

extern s128 D_006D1CD0;

/* Copies the cached mark matrix for target0 and reports failure without writing the output for any other name. */
extern "C" s32 GroundGenerator_getMatrix(u8 *arg0, s32 arg1, s32 arg2, s128 arg3, u8 *arg4) {
    if (sameName(arg3, D_006D1CD0)) {
        FIELD(arg4, s128, 0) = (s128) FIELD(arg0, s128, 0x20);
        FIELD(arg4, s128, 0x10) = (s128) FIELD(arg0, s128, 0x30);
        FIELD(arg4, s128, 0x20) = (s128) FIELD(arg0, s128, 0x40);
        FIELD(arg4, s128, 0x30) = (s128) FIELD(arg0, s128, 0x50);
        return 1;
    }
    return 0;
}
