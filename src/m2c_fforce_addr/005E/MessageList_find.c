/* matching device: -fforce-addr keeps the stack copy address in a1. */
#include "common.h"
#include "name_compare.h"

typedef struct { u128 a, b; } Name;
typedef struct { int count; Name *entries[]; } List;

/* The waiting message with the given name, or 0; all functions that send to or take from a pipe use it. */
Name *MessageList_find(List *list, const Name *key)
{
    Name copy;
    int i;
    int count = list->count;
    copy = *key;
    key = &copy;
    for (i = 0; i < count; ++i) {
        Name *entry = list->entries[i];
        int found = 0;
        if (sameName(entry->a, key->a))
            found = sameName(entry->b, key->b) != 0;
        if ((u8)found)
            return entry;
    }
    Name *result = 0;
    /* matching device: keep the index live on the no-match path. */
    __asm__("" : "+r"(result) : "r"(i));
    return result;
}
