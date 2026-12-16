#include "common.h"

typedef struct {
    u8 pad[0x354];
    s32 state;
} Entry;

static inline _Bool IsActive(Entry *e)
{
    return e->state == 3 || e->state == 4;
}

s32 func_005952B4(void *self)
{
    Entry **p = (Entry **)((u8 *)self + 0x3C);
    s32 i;
    s32 result = 1;
    for (i = 0; i < 2; ++i, ++p) {
        if (*p && IsActive(*p)) {
            result = 0;
            break;
        }
    }
    return result;
}
