#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack the four lane comparisons and test for a full match. */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

/* The two quadword reads and 0x70 stride suggest a name at the head of each entry. */
struct Name { v4si a, b; };

struct Entry {
    Name key;
    u8 data[0x50];
};

struct List {
    Entry *first;
    Entry *last;
    u8 pad8[0x468];
    Name key;
};

extern "C" Entry *func_004F2090(List *list)
{
    Entry *it = list->first;
    Entry *result;
    for (;;) {
        Entry *end = list->last;
        if (it == end) {
            result = 0;
            /* matching device: clear the result before the shared return. */
            asm("" : "+r"(result));
            break;
        }
        int found = Eq128(it->key.a, list->key.a) && Eq128(it->key.b, list->key.b);
        result = it++;
        if ((u8)found)
            break;
        /* matching device: separate the back edge from the success path. */
        asm("");
    }
    return result;
}
