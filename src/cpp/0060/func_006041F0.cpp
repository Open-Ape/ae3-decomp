/* Looks up the name of a text and compares it with two constant names. The caller gets no result. Names are inferred. */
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
    bool equal = false;
    u128 low = name.lo;
    u128 high = name.hi;
    /* matching device: load the second half before the first comparison. */
    asm("" : "=m"(copy.hi) : "r"(high));
    /* matching device: the first store waits for the second load. */
    asm("" : "=m"(copy.lo), "+r"(high));
    copy.lo = low;
    copy.hi = high;
    u64 differs = ~packedEqual(key.lo, low);
    /* matching device: read the 64-bit flag through its low word in t7, so the zero test stays a value. */
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    s32 same = flag;
    if (same)
        equal = equalHalf(key.hi, high);
    return equal;
}

extern "C" {
extern const Name D_0071BAC0, D_0071BAE0;
Name Octaword_fromText(const char *);
}

extern "C" void func_006041F0(void *, void *, const char **text)
{
    Name name = Octaword_fromText(*text);
    Name copy;
    if (!equalCopy(name, copy, D_0071BAC0))
        copy = D_0071BAE0; /* The second comparison is unused, only its copy remains. */
}
