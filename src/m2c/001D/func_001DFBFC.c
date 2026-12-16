#include "common.h"

typedef struct { s32 pad[2]; s32 h8; s32 hC; } S;
extern S *volatile D_0063F8E0;

void func_001DFBFC(void) {
    s32 i = D_0063F8E0->h8;
loop:
    if (i == D_0063F8E0->hC) {
        /* matching device: preserve the final counter on the loop exit. */
        __asm__("" : : "r"(i));
        return;
    }
    i += 2;
    goto loop;
}
