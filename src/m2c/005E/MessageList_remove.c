#include "common.h"
#include "name_compare.h"

typedef struct { u128 a, b; } Name;
typedef struct { int count; Name *entries[]; } List;

/* Takes the message with the given name out of the list without freeing it; the last message moves into its place. */
void MessageList_remove(List *list, const Name *key)
{
    Name copy;
    int count = list->count;
    /* matching device: keep the index in t4 while copying the key. */
    register int i asm("t4") = 0;
    __asm__("" : "+r"(i));
    copy = *key;
    key = &copy;
    if (count <= 0)
        return;
    do {
        /* matching device: hold the array base in t2 for both slot addresses. */
        register Name **base asm("t2") = list->entries;
        __asm__("" : "+r"(base));
        u32 offset = (u32)i * sizeof(*base);
        Name **slot = (Name **)(offset + (u32)base);
        Name *entry = *slot;
        int found = 0;
        if (sameNameAsm2(entry->a, key->a))
            found = sameNameAsm2(entry->b, key->b) != 0;
        if ((u8)found) {
            /* matching device: reread the count after a successful comparison. */
            int last = *(volatile int *)&list->count - 1;
            list->count = last;
            *slot = base[last];
            return;
        }
    } while (++i < count);
}
