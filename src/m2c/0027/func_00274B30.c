#include "common.h"

s32 func_00274A88();                              /* extern */

u8 *func_00274B30(u8 *dst, s8 *src) {
    u8 *p = dst;
    while (func_00274A88(*src)) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}
