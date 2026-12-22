#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 *arr;
} Mgr_00265434;

extern Mgr_00265434 *D_006496D8;

s32 func_0026355C(s32, s32, void *);

s32 func_002655B4(s32 i, s32 arg1, void *arg2)
{
    s32 r;

    if (D_006496D8 != 0) {
        s32 *arr = D_006496D8->arr;
        arr += i;
        r = func_0026355C(*arr, arg1, arg2);
    } else {
        r = 0;
    }
    return r;
}
