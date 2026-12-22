#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;

    bool empty() const { return equalHalf(lo, 0) && equalHalf(hi, 0); }

    bool operator==(const Name &other) const
    {
        return equalHalf(lo, other.lo) && equalHalf(hi, other.hi);
    }
};

extern "C" {
extern const Name D_006F23B0, D_006F23D0, D_006F23F0, D_006F2410;
extern const Name D_006F2430, D_006F2450, D_006F2470, D_006F2490;

void *func_00271668();
void *func_002716BC();
s32 func_0025C8D0(const Name &, u8);
void func_003714A0(Name *, void *, const Name &);
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, s32);
}

static inline void enable(void *table, const Name &name)
{
    /* matching device: prepare the third argument during the name copy. */
    register s32 on asm("a2") = 1;
    func_00371424(table, name, on);
}

/* Sets one flag, then reports whether the stored name is missing or its count is positive. */
static inline bool needsMark(Name &key, Name &value, Name &count)
{
    bool missing = false;
    void *table = func_00271668();
    enable(table, key = D_006F2430);
    void *lookup = func_002716BC();
    func_003714A0(&key, lookup, value = D_006F2450);
    if (key.empty() || (table = func_002716BC(), func_003713F8(table, count = D_006F2470)) > 0)
        missing = true;
    return missing;
}

extern "C" void func_00531CFC()
{
    Name current, key, next, value, count, last;

    void *table = func_002716BC();
    func_003714A0(&current, table, key = D_006F23B0);
    if (func_0025C8D0(key = D_006F23D0, 0)) {
        void *flags = func_00271668();
        func_00371424(flags, next = D_006F23F0, 1);
    }
    if (current == (next = D_006F2410)) {
        if (needsMark(key, value, count)) {
            void *flags = func_00271668();
            func_00371424(flags, last = D_006F2490, 1);
        }
    }
}
