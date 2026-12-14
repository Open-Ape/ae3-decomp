#include "common.h"

typedef struct {
    u16 pad[3];
    u16 val;
    int tail;
} Entry003A79E0;

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x6];
    Entry003A79E0 *entries;
} Obj003A79E0;

s32 func_003A7620(void *arg0);

s32 func_003A79E0(Obj003A79E0 *obj, u16 idx)
{
    if (func_003A7620(obj) != 0) return 0xFFFF;
    if (idx < obj->count) return obj->entries[idx].val;
    return 0xFFFF;
}
