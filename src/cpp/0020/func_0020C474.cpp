#include "common.h"

struct T { u128 a, b, c, d; bool b40; s32 i44; s32 i48; u128 e, f; };
extern "C" {
void *_Znwj(u32);
void func_004DDF20(void *, T *);

void *func_0020C474(u128 *src)
{
    void *p = _Znwj(0x80);
    T t;
    t.a = src[0];
    t.b = src[1];
    t.e = 0;
    t.f = 0;
    t.c = 0;
    t.d = 0;
    t.b40 = false;
    t.i44 = 2;
    t.i48 = 0;
    func_004DDF20(p, &t);
    return p;
}
}
