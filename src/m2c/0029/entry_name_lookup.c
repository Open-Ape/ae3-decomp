#include "common.h"
#include "mmi.h"

typedef struct { s128 low, high; } Name;
typedef struct { const char *key; int data[5]; } Entry;
extern void Octaword_fromText(Name *, const char *);
extern Entry D_00692030[];

static inline __attribute__((always_inline)) unsigned char matches(Name *wanted, const char *key)
{
    Name name;
    Octaword_fromText(&name, key);
    register u128 low __asm__("t6") = wanted->low;
    int same = EQ128(name.low, low) && EQ128(name.high, wanted->high);
    __asm__("" : "+r"(same));
    return same;
}

int func_0029BA28(Name *wanted)
{
    unsigned int i;
    for (i = 0; i < 3; i++) {
        int offset = i * sizeof(Entry);
        unsigned int base = (unsigned int)D_00692030;
        __asm__("" : "+r"(base));
        Entry *p = (Entry *)(offset + base);
        if (matches(wanted, p->key))
            return 1;
    }
    return 0;
}
