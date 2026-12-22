#include "common.h"

/* The lookup takes the second argument in its register; its checked-in definition reads only the first. */
s32 func_0023F5EC(s32 *, void *);
u8 func_0023F704(s32 *self, s32 index, s32 arg2);

s32 func_0023F6C4(s32 *self, s32 name, s32 arg2)
{
    return func_0023F704(self, func_0023F5EC(self, name), arg2);
}
