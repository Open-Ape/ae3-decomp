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

extern "C" Entry *func_0050E224(Entry *, Entry *, Entry *, s32);

extern "C" void func_0050E070(Array *array, Entry *src, s32 count)
{
    array->count = count;
    array->entries = new Entry[count];
    func_0050E224(src, src + array->count, array->entries, 0);
}
