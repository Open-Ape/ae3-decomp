#include "common.h"

/* matching device: disable sibling calls to share the alignment counter. */
void func_002BE124(s128 *dst, const s128 *src, s32 count)
{
    s32 offset = ((s32)dst / 16) & 3;
    if (offset != 0) {
        s32 left = 4 - offset;
        do {
            if (left <= 0)
                break;
            --left;
            *dst++ = *src++;
            if (--count <= 0)
                return;
        } while (1);
    }
    /* matching device: prefetch the current and following destination lines. */
    __asm__ volatile ("pref 0,0(%0)" : : "r"(dst));
    while (count > 4) {
        __asm__ volatile ("pref 0,64(%0)" : : "r"(dst));
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst += 4;
        src += 4;
        count -= 4;
    }
    while (count > 0) {
        *dst++ = *src++;
        --count;
    }
}
