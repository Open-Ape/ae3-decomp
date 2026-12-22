#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Packs the four word comparisons into one doubleword: all ones when the quadwords are equal. */
static inline u64 packedEqual(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    return full;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~packedEqual(a, b)));
    return result;
}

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
    u64 bits = packedEqual(key.lo, low);
    copy.lo = low;
    u64 inverted;
    /* matching device: keep the inversion a separate step. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    s32 same;
    /* matching device: the second store waits for the test and fills the branch delay slot. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inverted), "m"(copy.hi));
    copy.hi = high;
    return same && equalHalf(key.hi, high);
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
extern int D_006AE5D0;
extern const Name D_006E6D80, D_006E6DA0;
void func_0015A63C(void *);
}

/* Creates an item for a key. Its kind is 3, or depends on two special names when the flag is clear. */
extern "C" Item *func_0022D2B4(const Name *key, bool plain)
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
    item->table = &D_006AE5D0;
    item->field38 = 0;
    item->field4C = 0;
    func_0015A63C(item->block);
    return item;
}
