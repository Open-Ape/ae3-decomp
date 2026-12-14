#include "common.h"

typedef struct {
    s32 val;
    s32 pad[2];
} Entry003A7988;

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x6];
    Entry003A7988 *entries;
} Obj003A7988;

s32 func_003A7620(void *arg0);

Entry003A7988 *func_003A7988(Obj003A7988 *obj, u16 idx)
{
    if (func_003A7620(obj) != 0) return 0;
    if (idx < obj->count) return &obj->entries[idx];
    return 0;
}
