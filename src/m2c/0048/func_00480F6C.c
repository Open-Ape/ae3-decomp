#include "common.h"
#include "m2c_macros.h"

struct Entry *func_0047EB04(s32);                      /* static */
extern M2C_UNK D_006A51C0;

s32 func_00480F6C(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        goto block_2;
    }
    return ((s32 *)&D_006A51C0)[arg1];
block_2:
    return 0;
}
