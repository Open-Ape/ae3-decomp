#include "common.h"
typedef struct Obj {
    int ***(**vt)(struct Obj *, u128);
} Obj;
extern u128 D_007194C0; /* "iDashBallHolder" */
Obj *getTrapSingle(void);
/* Number of dash balls in the stage; nobody calls it. */
int trapSingle_countDashBalls(void)
{
    Obj *p = getTrapSingle();
    int ***q = p->vt[2](p, D_007194C0);
    return q ? (*q)[37] - (*q)[36] : 0;
}
