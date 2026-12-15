#include "common.h"

struct T;
extern "C" void func_0024EDF4(T *);
struct Sub { u8 pad[0x30]; T *arr[1]; };
struct S { u8 pad[0xC]; Sub sub; };

extern "C" s32 func_002522DC(S *p, s32 i)
{
    s32 r = 0;
    Sub *s = &p->sub;
    T *e = s->arr[i];
    if (e != 0) {
        func_0024EDF4(e);
        operator delete(e);
        s->arr[i] = 0;
        r = 1;
    }
    return r;
}
