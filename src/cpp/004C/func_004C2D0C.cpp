#include "common.h"

/* Sort by the hexadecimal suffix after the common prefix. */
struct List {
    u8 pad[0x10];
    u128 prefix;
    u8 **items;
    s32 count;
};

extern "C" u32 strlen(const char *);
extern "C" s32 func_00189B84(const u8 *);

extern "C" void func_004C2D0C(List *p)
{
    u8 **sorted = new u8 *[p->count];
    u128 prefix = p->prefix;
    s32 length = strlen((const char *)&prefix);
    for (s32 i = 0; i < p->count; ++i) {
        s32 index = 0;
        s32 best = 0x7FFFFFFF;
        for (s32 j = 0; j < p->count; ++j) {
            u8 *s = p->items[j];
            if (s) {
                s32 value = func_00189B84(s + length);
                if (value < best) {
                    best = value;
                    index = j;
                }
            }
        }
        sorted[i] = p->items[index];
        p->items[index] = 0;
    }
    for (s32 i = 0; i < p->count; ++i)
        p->items[i] = sorted[i];
    delete[] sorted;
}
