#include "common.h"
#include "name_compare.h"

struct Name {
    u128 lo, hi;
};

/* Compares a key with a constant name through a local copy of that name. */
static inline bool equalCopy(const Name &key, Name &copy, const Name &name)
{
    u128 low = name.lo;
    u128 high = name.hi;
    /* matching device: the first store waits for the second load. */
    asm("" : "=m"(copy.lo), "+r"(high));
    u64 bits = equalWords(key.lo, low);
    copy.lo = low;
    u64 inverted;
    /* matching device: keep the inversion a separate step. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    s32 same;
    /* matching device: the second store waits for the test and fills the branch delay slot. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inverted), "m"(copy.hi));
    copy.hi = high;
    return same && sameName(key.hi, high);
}

/* Partial layout. Field names are placeholders. */
struct Item {
    int *table;
    bool flag;
    Name key;
    s32 pad30;
    s32 kind;
    s32 field38;
    s32 pad3C[4];
    s32 field4C;
    u8 block[16];
};

extern "C" {
extern int StrDemoScene_vtable;
extern const Name D_006E6D80, D_006E6DA0;
void ProcessList_construct(void *);
}

/* Creates an item for a key. Its kind is 3, or depends on two special names when the flag is clear. */
extern "C" Item *StrDemoScene_create(const Name *key, bool plain)
{
    Name first, second;
    s32 kind = 3;
    if (!plain) {
        if (equalCopy(*key, first, D_006E6D80))
            kind = 0;
        else if (equalCopy(*key, second, D_006E6DA0))
            kind = 1;
        else
            kind = 2;
    }

    Item *item = new Item;
    item->flag = false;
    item->key = *key;
    item->kind = kind;
    item->table = &StrDemoScene_vtable;
    item->field38 = 0;
    item->field4C = 0;
    ProcessList_construct(item->block);
    return item;
}
