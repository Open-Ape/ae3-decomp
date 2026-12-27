#include "common.h"
#include "name_compare.h"

typedef struct { s128 low, high; } Name;
typedef struct { int id; const char *key; int data[3]; } Entry;
extern void Octaword_fromText(Name *, const char *);
extern Entry D_006E7140[];
extern const char D_006E6D08[];

static inline __attribute__((always_inline)) unsigned char matches(Name *wanted, const char *key)
{
    Name name;
    Octaword_fromText(&name, key);
    register u128 low __asm__("t7") = wanted->low;
    int same = sameName(low, name.low) && sameName(wanted->high, name.high);
    __asm__("" : "+r"(same));
    return same;
}

/* Tells whether a real-time demo is one of the five after a boss fight that probably play in the room of the commander. */
int strDemo_isCommanderDemo(Name *wanted)
{
    int i;
    for (i = 0; i < 5; i++) {
        int offset = i * sizeof(Entry);
        char *base = (char *)D_006E7140;
        __asm__("" : "+r"(base));
        Entry *p = (Entry *)(base + offset);
        if (matches(wanted, p->key))
            return 1;
    }
    return 0;
}

/* Tells whether a real-time demo is the one at the end of Mesal Gear Solid. */
int strDemo_isMesalGearDemo(Name *wanted)
{
    return matches(wanted, D_006E6D08);
}
