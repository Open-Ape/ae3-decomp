#include "common.h"

typedef struct Obj {void (**vt)(struct Obj*,u8);} Obj;

extern "C" void func_003A5C34(Obj *p,bool x)
{
    ((bool *)p)[92] = x;
    p->vt[13](p, x);
}
