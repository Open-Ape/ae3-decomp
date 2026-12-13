#include "common.h"

typedef struct Obj {
    void (**vt)(struct Obj *);
} Obj;
void func_0058440C(void *);

void func_005843D4(u8 **p)
{
    Obj *q = (Obj *)(p[14] + 96);
    q->vt[0](q);
    func_0058440C(p);
}
