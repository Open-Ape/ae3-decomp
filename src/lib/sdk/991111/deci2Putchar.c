#include "common.h"

extern s32 D_006A178C;
extern char D_0076A3C0[];
s32 kputs(char *buf);

void deci2Putchar(s32 c) {
    s32 i;

    if (D_006A178C >= 0x7E) {
        D_006A178C = 0;
        D_0076A3C0[0x7F] = 0;
        kputs(D_0076A3C0);
    }
    i = D_006A178C;
    if (c == '\n') {
        D_006A178C = 0;
        D_0076A3C0[i] = c;
        D_0076A3C0[i + 1] = 0;
        kputs(D_0076A3C0);
    } else {
        D_006A178C = i + 1;
        D_0076A3C0[i] = c;
    }
}
