#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

static inline s32 equalHalf(s128 a, s128 b)
{
    u64 inv = nameDifference(a, b);
    s32 same;
    /* matching device: reserve t6 until the four packed flags have been tested. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv) : "t6");
    return same;
}

static inline s32 copyLow(s128 a, s128 b, s128 &copy)
{
    s128 mask = m2c_ee_pceqw(a, b);
    /* matching device: reduce the second low half in t7. */
    register s32 same asm("t7");
    u64 inv = ~(u64)m2c_ee_ppach(0, mask);
    /* matching device: keep the low half live through the comparison. */
    asm("" : "+r"(b) : "r"(mask));
    copy = b;
    /* matching device: test all four packed flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv));
    return same;
}

/* The lookup and both comparisons use a pair of aligned quadwords. */
struct Name {
    s128 a, b;
    Name() {}
    Name(const Name &o) { a = o.a; b = o.b; }
    bool operator==(const Name &n) const
    {
        s32 low = equalHalf(a, n.a);
        /* matching device: clear t6 in the branch delay slot. */
        register s32 match asm("t6") = 0;
        if (low) {
            /* matching device: the upper mask and the Boolean result use distinct registers. */
            asm("sltu %0,$0,%1" : "=&r"(match) : "r"(equalHalf(b, n.b)));
        }
        s32 flag = (u8)match;
        /* matching device: retain the full result across the byte conversion. */
        asm("" : "+r"(flag) : "r"(match));
        return flag;
    }
};

static inline bool compareSecond(const Name &key, Name &copy, const Name &in)
{
    /* matching device: hold the second low half in t6. */
    register s128 low asm("t6") = in.a;
    s128 high = in.b;
    s32 eq = copyLow(key.a, low, copy.a);
    /* matching device: defer the copy until the first comparison. */
    asm("" : "+r"(high) : "r"(eq));
    copy.b = high;
    /* matching device: keep the second result in t3 across the short circuit. */
    register s32 matched asm("t3") = 0;
    if (eq) {
        /* matching device: separate the upper comparison and its Boolean result. */
        asm("sltu %0,$0,%1" : "=&r"(matched) : "r"(equalHalf(key.b, high)));
    }
    s32 flag = (u8)matched;
    /* matching device: preserve the word result through the byte conversion. */
    asm("" : "+r"(flag) : "r"(matched));
    return flag;
}

extern "C" {
extern Name D_006EBB70, D_006EBB90, D_006EBBB0;
s32 *getGameValues(void);
Name *Variables_getText(Name *out, s32 *owner, const Name *name);
}

/* Says whether the story is finished, so that the monkeys of the second round are there as well. */
extern "C" bool monkeyMap_isAfterFirstRound(void)
{
    Name n;
    s32 *owner = getGameValues();
    {
        Name key(D_006EBB70);
        Variables_getText(&n, owner, &key);
    }
    Name first, second;
    return n == (first = D_006EBB90) || compareSecond(n, second, D_006EBBB0);
}
