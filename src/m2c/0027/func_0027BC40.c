#include "common.h"

typedef struct N { u8 pad[0x20]; s32 *b; s32 *e; u8 pad2[4]; u8 b2C; u8 pad3[3]; struct N *c[8]; } N;

void func_0027BC40(N *n) {
    u32 i;
    s32 k;
    i = 0;
loop:
    if (i < (u32)(n->e - n->b)) {
        i++;
        goto loop;
    }
    if (n->b2C) {
        for (k = 0; k < 8; k++) {
            if (n->c[k]) {
                func_0027BC40(n->c[k]);
            }
        }
    }
}
