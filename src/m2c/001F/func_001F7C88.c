#include "common.h"

s32 func_001F7B28(s32);                             /* extern */

s32 func_001F7C88(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = func_001F7B28(arg1);
    return temp_s0 - func_001F7B28(arg0);
}
