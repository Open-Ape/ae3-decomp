#include "common.h"
#include "mmi.h"

typedef struct { s128 low, high; } Name;
typedef struct { const char *key; int value; } Entry;
extern void Octaword_fromText(Name *, const char *);
extern Entry D_006EF5B0[], D_006EF630[];

static inline __attribute__((always_inline)) int lookup(Name *wanted, Entry *p)
{
    for (; p->key; p++) {
        Name name;
        Octaword_fromText(&name, p->key);
        register u128 low __asm__("t7") = wanted->low;
        int same = EQ128(low, name.low) && EQ128(wanted->high, name.high);
        __asm__("" : "+r"(same));
        if ((unsigned char)same)
            return p->value;
    }
    return 0;
}

int func_00290B1C(Name *wanted)
{
    return lookup(wanted, D_006EF5B0);
}

int func_00290BC0(Name *wanted)
{
    return lookup(wanted, D_006EF630);
}
