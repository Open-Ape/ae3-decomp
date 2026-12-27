#include "common.h"

s32 kCopy_systemCallTable(u32 *dst, u32 *src, u32 n) {
    u32 i;
    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}
