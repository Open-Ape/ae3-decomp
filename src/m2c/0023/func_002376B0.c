#include "common.h"

typedef struct { s32 pad[7], a[8], b[12], c, d, e, f; } State;
extern State D_00649910;

void func_002376B0(void)
{
    State *s = &D_00649910;
    s32 i = 0;
loop: {
    u8 *entry = (u8 *)s + i * 4;
    *(s32 *)(entry + 0x3C) = 2;
    }
    if (++i < 12) goto loop;
    for (i = 0; i < 8; i++) s->a[i] = 2;
    s->f = 1;
    s->d = 2;
    s->e = 4;
    s->c = 7;
}
