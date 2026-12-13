#include "common.h"
typedef struct Obj {
    int ***(**vt)(struct Obj *, u128);
} Obj;
extern u128 D_007194C0;
Obj *func_0037D348(void);
int func_0037D37C(void)
{
    Obj *p = func_0037D348();
    int ***q = p->vt[2](p, D_007194C0);
    return q ? (*q)[37] - (*q)[36] : 0;
}
