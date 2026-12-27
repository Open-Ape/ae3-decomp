#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline int allEqual(Halves packed)
{
    int result;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

/* matching device: keep the two loads and the two local stores in lane order. */
static inline u8 same(const Name *a, const volatile Name *b, volatile Name *key)
{
    u8 result = 0;
    u128 lo = b->lo;
    u128 hi = b->hi;
    Words eq = __builtin_mips5900_pceqw((Words)a->lo, (Words)lo);
    Halves packed;

    /* matching device: store each lane after its corresponding comparison step. */
    __asm__("" : "+r"(lo) : "r"(eq));
    key->lo = lo;
    packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)eq);
    __asm__("" : "+r"(hi) : "r"(packed));
    key->hi = hi;
    if (allEqual(packed)) {
        eq = __builtin_mips5900_pceqw((Words)a->hi, (Words)hi);
        packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)eq);
        result = allEqual(packed) != 0;
    }
    return result;
}

extern Name D_00708CD0, D_00708CF0, D_00708D10;

s32 monkeyWeapon_isInHand(const Name *name)
{
    Name keys[3];
    s32 found = 0;

    if (same(name, &D_00708CD0, &keys[0]) ||
        same(name, &D_00708CF0, &keys[1]) ||
        same(name, &D_00708D10, &keys[2]))
        found = 1;
    return found;
}
