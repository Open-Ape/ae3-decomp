#include "common.h"

typedef struct {
    s32 *begin;
    s32 *end;
    s32 unk8;
    s32 *more;
} Arr_002801A8;

typedef struct {
    u8 pad[0x24];
    Arr_002801A8 *arr;
} S_002801A8;

s32 func_002801A8(S_002801A8 *p, u32 i)
{
    Arr_002801A8 *a = p->arr;
    s32 *e = a->begin + i;
    u32 n = a->end - a->begin;

    if (i < n) {
        return *e;
    }
    {
        s32 *m = a->more;
        m += i - n;
        return *m;
    }
}
