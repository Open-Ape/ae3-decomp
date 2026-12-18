#include "common.h"

typedef struct { u8 pad[0x84]; void **first, **last; } Table;
void *func_00371E38(void *);

s32 func_0037C9EC(Table **arg)
{
    s32 count = 0;
    void **p = (*arg)->first;

    goto top;
more:
    func_00371E38(*p);
    ++count;
    ++p;
top:
    if (p != (*arg)->last)
        goto more;
    return count;
}
