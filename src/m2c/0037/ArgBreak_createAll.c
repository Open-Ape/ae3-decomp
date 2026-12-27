#include "common.h"

typedef struct { u8 pad[0x84]; void **first, **last; } Table;
void *BreakableEntity_create(void *);

/* Creates all remembered breakable objects again from their settings and returns how many; nobody calls it. */
s32 ArgBreak_createAll(Table **arg)
{
    s32 count = 0;
    void **p = (*arg)->first;

    goto top;
more:
    BreakableEntity_create(*p);
    ++count;
    ++p;
top:
    if (p != (*arg)->last)
        goto more;
    return count;
}
