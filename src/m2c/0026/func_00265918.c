#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 *arr;
} Mgr_00265918;

extern Mgr_00265918 *D_006496D8;

u8 func_00263154(void *, s32);

u8 func_00265918(s32 i, s32 arg1)
{
    s32 *arr = D_006496D8->arr;
    arr += i;
    return func_00263154(*arr, arg1);
}
