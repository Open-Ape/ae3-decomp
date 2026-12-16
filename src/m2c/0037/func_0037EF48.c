#include "common.h"

typedef struct { u128 lo, hi; } Name;

void *func_00268AA4(void *);
s32 func_00256444(void *, const void *);
s32 func_00256490();

s32 func_0037EF48(void ***owner, const Name *key, s32 mode)
{
    Name copy = *key;
    void *table = func_00268AA4(**owner);
    /* matching device: hold the predicate separately from the lookup result. */
    register s32 result asm("t7") = 0;
    if (table) {
        s32 id = func_00256444(table, &copy);
        result = 0;
        if (id >= 0) {
            func_00256490(table, id, mode);
            result = 1;
        }
    }
    __asm__("" : "+r"(result));
    return result;
}
