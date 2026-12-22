#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4EF0;

s32 func_00476FD4(s32 arg0, s32 arg1) {
    if (arg1 < 1) {
        return ((s32 *)&D_006A4EF0)[arg1];
    }
    return 0;
}
