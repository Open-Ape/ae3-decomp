/* matching device: -fforce-addr keeps the stack copy address in a1. */
#include "common.h"
#include "mmi.h"

typedef struct { u128 a, b; } Name;
typedef struct { int count; Name *entries[]; } List;

Name *func_005E9A20(List *list, const Name *key)
{
    Name copy;
    int i;
    int count = list->count;
    copy = *key;
    key = &copy;
    for (i = 0; i < count; ++i) {
        Name *entry = list->entries[i];
        int found = 0;
        if (EQ128(entry->a, key->a))
            found = EQ128(entry->b, key->b) != 0;
        if ((u8)found)
            return entry;
    }
    Name *result = 0;
    /* matching device: keep the index live on the no-match path. */
    __asm__("" : "+r"(result) : "r"(i));
    return result;
}
