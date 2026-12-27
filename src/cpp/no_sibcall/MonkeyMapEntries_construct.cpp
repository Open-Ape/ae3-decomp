/* matching device: -fno-optimize-sibling-calls keeps the copy call in the constructor */
#include "common.h"

struct Entry {
    u128 data[3];
    Entry() {}
};

struct Array {
    Entry *entries;
    s32 count;
};

extern "C" Entry *vector_copyConst_MonkeyMapEntry(Entry *, Entry *, Entry *, s32);

/* Makes the list of monkeys of one stage as a copy of the entries that were read. */
extern "C" void MonkeyMapEntries_construct(Array *array, Entry *src, s32 count)
{
    array->count = count;
    array->entries = new Entry[count];
    vector_copyConst_MonkeyMapEntry(src, src + array->count, array->entries, 0);
}
