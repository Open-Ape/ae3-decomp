#include "common.h"

typedef struct Obj {
    void (**vt)(struct Obj *);
} Obj;

void func_0051D180(u8 *p, u8 *end)
{
    while (p != end) {
        Obj *q = (Obj *)p;
        p += 96;
        q->vt[0](q);
    }
}
