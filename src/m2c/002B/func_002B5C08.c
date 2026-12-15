#include "common.h"

typedef struct {
    u8 pad[0x194];
    s32 state[8];
} S_002B5C08;

s32 func_002B5C08(S_002B5C08 *p, s32 i)
{
    s32 n = 0;

loop:
    if (p->state[i] != 2) {
        i = (i != 7) ? i + 1 : 1;
        n++;
        goto loop;
    }
    return n;
}
