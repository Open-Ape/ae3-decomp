#include "common.h"

u8 func_001DA138(s32 arg0, u8 *arg1, s8 *arg2) {
    s32 n;
    u8 *p;

    n = 0;
    while (*arg2 != 0) {
        arg2++;
        n++;
    }
    arg1[8] = 0;
    p = arg1 + 0x48;
    while (n != 0) {
        *--p = *--arg2;
        if (((s8 *)arg1)[8] != 0) {
            return 0;
        }
        n--;
    }
    *(u8 **)arg1 = p;
    return 1;
}
