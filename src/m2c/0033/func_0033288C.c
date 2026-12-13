#include "common.h"

typedef struct Obj {
    void (**vt)(struct Obj *, u8);
} Obj;

void func_0033288C(Obj *p, u8 x)
{
    p->vt[12](p, x);
    ((u8 *)p)[117] = x;
}
