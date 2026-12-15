// func_0025D4C4 / func_0025D4FC: constructor (C2 / C1) of a class without vtable (placeholder name B_0025D4C4)
#include "common.h"

struct B_0025D4C4 {
    B_0025D4C4();
    s32 unk0;
    s32 count;
    s32 a[16];
    s32 b[16];
    s32 c[16];
};

B_0025D4C4::B_0025D4C4()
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
