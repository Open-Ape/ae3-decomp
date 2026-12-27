#include "common.h"

struct Name {
    u128 a, b;
};

extern Name D_007049C0;
extern "C" void *_Znwj(u32) throw();
extern "C" void monkey_SlipProcess_construct(void *, void *, Name, s32) throw();

extern "C" void *monkeyProcess_createSlip(void *owner)
{
    Name n;
    void *p = _Znwj(0x80);
    n = D_007049C0;
    monkey_SlipProcess_construct(p, owner, n, 0);
    return p;
}
