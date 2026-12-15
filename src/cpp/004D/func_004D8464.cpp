#include "common.h"

struct Name { u128 a, b; };

extern "C" Name D_006DF560;
extern "C" void func_00255A4C(Name *);

extern "C" void func_004D8464()
{
    Name n = D_006DF560;
    char *bufs[8];
    s32 i;
    func_00255A4C(&n);
    for (i = 0; i < 8; i++) {
        bufs[i] = new char[0x3000];
    }
    for (s32 j = 0; j < 8; j++) {
        delete[] bufs[j];
    }
}
