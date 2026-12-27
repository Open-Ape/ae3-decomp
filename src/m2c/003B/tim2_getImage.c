#include "common.h"
#include "m2c_macros.h"

/* Returns the pixels of one mipmap level of a TIM2 picture, or 0 if it has fewer levels. */
void *tim2_getImage(void *arg0, s32 arg1) {
    u8 n;
    u8 *p;
    s32 *q;

    n = M2C_FIELD(arg0, u8 *, 0x11);
    if (arg1 >= n) {
        return NULL;
    }
    p = (u8 *)arg0 + M2C_FIELD(arg0, u16 *, 0xC);
    if (n == 1) {
        return p;
    }
    if (arg1 > 0) {
        q = (s32 *)((u8 *)arg0 + 0x40);
        do {
            arg1--;
            p += *q;
            q++;
        } while (arg1 != 0);
    }
    return p;
}
