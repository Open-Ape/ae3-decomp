#include "common.h"

typedef struct {
    u8 pad[0xC];
    s32 *begin;
    s32 *end;
} S_00278DE8;

s32 func_00278DE8(S_00278DE8 *p, s32 i)
{
    if (i >= 0 && i < p->end - p->begin) {
        u8 *e = (u8 *)p->begin + i * 4;
        return *(s32 *)e;
    }
    return 0;
}
