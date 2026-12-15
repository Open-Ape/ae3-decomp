#include "common.h"

struct Name {
    u128 a, b;
};

extern Name D_007049C0;
extern "C" void *_Znwj(u32) throw();
extern "C" void func_005580A4(void *, void *, Name, s32) throw();

extern "C" void *func_0030C670(void *owner)
{
    Name n;
    void *p = _Znwj(0x80);
    n = D_007049C0;
    func_005580A4(p, owner, n, 0);
    return p;
}
