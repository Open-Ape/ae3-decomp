#include "common.h"

s32 func_0020A6D8(s32 *arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 sum = 0;

    for (i = 0; i < arg1; i++) {
        sum += arg0[i];
        if (sum > arg2) {
            return i;
        }
    }
    return -1;
}
