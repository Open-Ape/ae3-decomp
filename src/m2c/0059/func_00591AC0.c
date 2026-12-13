#include "common.h"
#include "mmi.h"
extern u128 D_0070CA70, D_0070CA80, D_0070CA90;
typedef struct Obj {
    void *(**vt)(struct Obj *, u128);
} Obj;
int func_00221644(void);
void *func_00591AC0(u8 *p, u128 v)
{
    u128 key;
    if (EQ128(v, D_0070CA70))
        return p + 88;
    if (EQ128(v, D_0070CA80))
        return p + 1704;
    key = D_0070CA90;
    if (EQ128(v, key)) {
        Obj *q = (Obj *)func_00221644();
        return q->vt[2](q, key);
    }
    return 0;
}
