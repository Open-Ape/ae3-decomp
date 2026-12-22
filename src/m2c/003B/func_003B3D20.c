#include "common.h"

s32 func_003B3D80();                                /* extern */

u32 func_003B3D20(char *arg0) {
    return (u32) (((func_003B3D80(arg0) + 0x7F) & ~0x7F) * 0x10) >> 4;
}
