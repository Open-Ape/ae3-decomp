#include "common.h"

typedef struct {
    u8 pad[0x50];
    u128 m;
} Obj_00256554;

typedef struct {
    s32 unk0;
    Obj_00256554 **arr;
} Tbl_00256554;

s32 func_00256444(Tbl_00256554 **p);

u128 *func_00256554(Tbl_00256554 **p)
{
    s32 i = func_00256444(p);
    Obj_00256554 **arr = (*p)->arr;
    arr += i;
    return &(*arr)->m;
}
