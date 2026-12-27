// MonkeyPacks_construct_base / MonkeyPacks_construct: constructor (C2 / C1) of a class without vtable
#include "common.h"

struct MonkeyPacks {
    MonkeyPacks();
    s32 unk0;
    s32 count;
    s32 a[16];
    s32 b[16];
    s32 c[16];
};

MonkeyPacks::MonkeyPacks()
{
    count = 0;
    s32 i = 0;
loop:
    {
        s32 *q = a;
        q[i] = -1;
        q[i + 16] = 0;
        q[i + 32] = 0;
    }
    i++;
    if (i < 16) {
        goto loop;
    }
}
