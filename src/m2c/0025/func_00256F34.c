#include "common.h"

typedef struct {
    s32 unk0;
    s8 *buf;
    u8 pad[0xC];
    s32 width;
} S_00256F34;

void func_00256F34(S_00256F34 *p, s32 row, s8 *s)
{
    s32 i;

    /* matching device: keep the width separate from the row stride. */
    register s32 w asm("t6") = p->width;
    register s32 stride asm("t7") = w + 1;
    __asm__("" : "+r"(stride) : "r"(w));

    row *= stride;
    for (i = 0; i < p->width; i++) {
        p->buf[row + i] = s[i];
        if (s[i] == -1 || s[i] == -2) {
            break;
        }
    }
}
