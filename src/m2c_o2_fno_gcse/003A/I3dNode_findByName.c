/* matching device: -fno-gcse preserves the retail instruction order. */
#include "common.h"

typedef struct { u8 pad[12]; const char *name; } Entry;
typedef struct { u32 pad; u32 count; Entry *entries; } Table;

int strcmp(const char *, const char *);

static inline Entry *entry_at(Entry *entries, s32 index)
{
    return (Entry *)((u8 *)entries + index * sizeof(Entry));
}

/* Searches a sorted list of records by name and returns the index, or -1. */
s32 I3dNode_findByName(Table *p, const char *name)
{
    /* matching device: retain the register for n. */
    register s32 n asm("s2") = (p->count << 8) >> 8;
    Entry *entries = p->entries;
    if ((p->count << 8) >> 8) {
        s32 high = n - 1, low = 0;
        do {
            s32 mid = low + ((high - low) >> 1);
            s32 cmp = strcmp(name, entry_at(entries, mid)->name);
            if (cmp < 0)
                high = mid - 1;
            else if (cmp > 0)
                low = mid + 1;
            else
                return mid;
        } while (low <= high);
    }
    return -1;
}
