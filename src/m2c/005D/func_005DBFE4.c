#include "common.h"

s128 *func_005DBFE4(s128 *arg0, s128 *arg1, s128 *arg2) {
    s32 n = (s32)((u8 *)arg1 - (u8 *)arg0) >> 5;
    for (; n > 0; n--) {
        arg2[0] = arg0[0];
        arg2[1] = arg0[1];
        arg0 += 2;
        arg2 += 2;
    }
    return arg2;
}
