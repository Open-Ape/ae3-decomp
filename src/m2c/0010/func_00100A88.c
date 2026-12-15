#include "common.h"

typedef struct { u8 pad[0x18]; s32 h18; } S;

s32 func_00100A88(S *p, s32 off) {
    u8 *q = (u8 *)p + p->h18 + off;
    u16 a = ((u16 *)q)[0];
    u16 n = ((u16 *)q)[1] - a;
    s32 c = 0;
    q += a;
    while (n != 0) {
        u16 l = ((u16 *)q)[1];
        c++;
        n -= l;
        q += l;
    }
    return c;
}
