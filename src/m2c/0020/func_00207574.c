#include "common.h"
#include "mmi.h"

typedef struct { u128 low, high; } Name;
typedef struct { const char *key; s32 value; } Entry;
/* The 96-byte local table ends with a null key. */
typedef struct { Entry entries[12]; } Table;

extern const Table D_006DE858;
void Octaword_fromText(Name *, const char *);

s32 func_00207574(const Name *wanted)
{
    Table table = D_006DE858;
    const Entry *p = table.entries;
    if (p->key) {
        /* matching device: start the cursor after the empty-table check. */
        asm("" : "+r"(p));
        do {
            Name name;
            Octaword_fromText(&name, p->key);
            /* matching device: compare the low half in t7. */
            register u128 low asm("t7") = wanted->low;
            s32 same = EQ128(low, name.low) && EQ128(wanted->high, name.high);
            if ((u8)same)
                return p->value;
            ++p;
        } while (p->key);
    }
    return 0;
}
