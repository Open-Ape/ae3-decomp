#include "common.h"
#include "m2c_ee_packed.h"

/* Compares two quadwords: all four word comparisons are packed into one doubleword of ones when they are equal. */
static inline s64 equalFirst(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 mask = packed;
    u64 inverse;
    /* matching device: invert the packed mask in one doubleword instruction. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(mask));
    s64 result = 0;
    if (inverse == 0) {
        result = 1;
        mask = 0; /* matching device: a dead store delays the conversion of this branch into a compare. */
    }
    return result;
}

static inline s32 equalSecond(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: collapse the packed mask into one flag. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

/* Each name spans two consecutive quadwords. */
struct Name {
    u128 a, b;
    bool operator==(const Name &n) const { return equalFirst(a, n.a) && equalSecond(b, n.b); }
    bool empty() const { return equalFirst(a, 0) && equalSecond(b, 0); }
};

struct Table {
    Name a[16], b[16];
};

extern "C" {
s32 func_0025C638(const Name *);
s32 func_0025C794(const Name *);
}

/* Look a name up in both lists; a name in neither is added to one of them. Returns whether it is in the first list. */
extern "C" s32 func_004F22A4(Table *table, const Name *key)
{
    int i, j;
    for (i = 0; i < 16; ++i) {
        const Name &row = table->a[i];
        if (row == *key)
            return 1;
        if (row.empty())
            break;
    }
    for (j = 0; j < 16; ++j) {
        const Name &row = table->b[j];
        if (row == *key)
            return 0;
        if (row.empty())
            break;
    }
    if (func_0025C638(key) < func_0025C794(key)) {
        table->a[i] = *key;
        return 1;
    }
    table->b[j] = *key;
    return 0;
}
