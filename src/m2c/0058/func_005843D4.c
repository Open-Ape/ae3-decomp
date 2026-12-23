#include "common.h"

typedef struct Obj {
    void (**vt)(struct Obj *);
} Obj;
s32 func_0058440C(void *);

s32 func_005843D4(u8 **p)
{
    Obj *q = (Obj *)(p[14] + 96);
    q->vt[0](q);
    return func_0058440C(p);
}
