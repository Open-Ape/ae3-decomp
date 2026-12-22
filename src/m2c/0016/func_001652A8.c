#include "common.h"

int func_00164AFC(void *);                           /* extern */
extern s32 **D_0063D570;

s32 func_001651E4(u16 *);
s32 func_00164C7C(s32 **, u16);

void *func_001652A8(u16 *arg0)
{
    void *obj;
    if (func_001651E4(arg0) != 0)
        obj = (void *)func_00164C7C(D_0063D570, *arg0);
    else
        obj = (void *)func_00164AFC(D_0063D570);
    return obj;
}
