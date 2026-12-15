#include "common.h"

struct T { u128 a, b, c, d; bool b40; s32 i44; s32 i48; };
extern "C" {
void *_Znwj(u32);
void func_004DDF20(void *, T *);

void *func_0020C3F8(u128 *x, u128 *y)
{
    void *p = _Znwj(0x80);
    T t;
    t.a = x[0];
    t.b = x[1];
    t.c = y[0];
    t.d = y[1];
    t.b40 = false;
    t.i44 = 0;
    t.i48 = 0;
    func_004DDF20(p, &t);
    return p;
}
}
