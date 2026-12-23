#include "common.h"
#include "mmi.h"
extern u128 D_0070CA70, D_0070CA80, D_0070CA90;
typedef struct Obj {
    void *(**vt)(struct Obj *, u128);
} Obj;
int getPlayer(void);
void *genieEntity_query(u8 *p, u128 v)
{
    u128 key;
    if (EQ128(v, D_0070CA70))
        return p + 88;
    if (EQ128(v, D_0070CA80))
        return p + 1704;
    key = D_0070CA90;
    if (EQ128(v, key)) {
        Obj *q = (Obj *)getPlayer();
        return q->vt[2](q, key);
    }
    return 0;
}
