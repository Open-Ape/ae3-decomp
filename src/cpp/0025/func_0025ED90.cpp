/* Returns the first 64-byte entry whose object fails the func_0037052C test, or null. */
#include "common.h"

struct Entry {
    void *obj;
    u8 pad[0x3C];
};

struct List {
    u8 pad[8];
    Entry *entries;
    s32 count;
};

extern "C" s32 func_0037052C(void *);

extern "C" Entry *func_0025ED90(List *l)
{
    s32 i;
    for (i = 0; i < l->count; i++) {
        u8 *e = (u8 *)l->entries + i * 64;
        if (!(u8)func_0037052C(((Entry *)e)->obj))
            return (Entry *)((u8 *)l->entries + i * 64);
    }
    return 0;
}
