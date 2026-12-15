#include "common.h"

s32 func_0029C1F4(u32);

u32 func_0029C260(u32 n, u8 up) {
    u32 i = up ? n + 1 : n - 1;
    while (i < 27) {
        if (func_0029C1F4(i)) {
            return i;
        }
        i = up ? i + 1 : i - 1;
    }
    return n;
}
