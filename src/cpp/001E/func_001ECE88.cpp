#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: pack four word comparisons into the low 64 bits. */
static inline u64 maskFor(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    return full;
}

static inline s32 equal(u128 a, u128 b)
{
    u64 n = ~maskFor(a, b);
    s32 result;
    /* matching device: test all 64 bits before converting to a Boolean. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

static inline s32 equalFirst(u128 a, u128 b)
{
    u64 n;
    s32 result;
    /* matching device: schedule the inversion independently of the incoming key copy. */
    asm("nor %0,$0,%1" : "=r"(n) : "r"(maskFor(a, b)));
    /* matching device: delay the reuse of the incoming key pointer until after this test. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(n) : "a0");
    return result;
}

/* The two halves of a key occupy consecutive quadwords. */
struct Key {
    u128 a, b;
    bool matchesFirst(const Key &k) const
    {
        return equalFirst(a, k.a) && equal(b, k.b);
    }

    bool operator==(const Key &k) const
    {
        return equal(a, k.a) && equal(b, k.b);
    }
};

extern "C" {
extern Key D_006DC220;
extern Key D_006DC240;
extern Key D_006DC260;
extern Key D_006DC280;
extern Key D_006DC2A0;
extern Key D_006DC2C0;
extern Key D_006DC2E0;
}

extern "C" s32 func_001ECE88(Key key)
{
    Key ref0;
    ref0 = D_006DC220;
    if (key.matchesFirst(ref0))
        return 0;
    Key ref1;
    ref1 = D_006DC240;
    if (key == ref1)
        return 1;
    Key ref2;
    ref2 = D_006DC260;
    if (key == ref2)
        return 2;
    Key ref3;
    ref3 = D_006DC280;
    if (key == ref3)
        return 3;
    Key ref4;
    ref4 = D_006DC2A0;
    if (key == ref4)
        return 5;
    Key ref5;
    ref5 = D_006DC2C0;
    if (key == ref5)
        return 4;
    Key ref6;
    ref6 = D_006DC2E0;
    return key == ref6 ? 6 : 0;
}
