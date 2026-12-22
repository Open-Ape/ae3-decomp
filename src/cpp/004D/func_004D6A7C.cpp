#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Low 64 bits of the packed equality mask: all ones when the four words are equal. */
static inline u64 equalMask(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    return packed;
}

/* Each name is compared as two groups of four words. */
static inline bool equalHalf(u128 a, u128 b)
{
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~equalMask(a, b)));
    return result;
}

struct Name {
    u128 lo, hi;
    Name(const Name &o) { *this = o; }

    bool operator==(Name o) const { return equalHalf(lo, o.lo) && equalHalf(hi, o.hi); }

    /* The first test of a chain. It schedules the result clear after the flag test. */
    bool matches(Name o) const
    {
        u128 a = lo, b = o.lo, c = hi, d = o.hi;
        u64 bits = equalMask(a, b);
        /* matching device: invert the mask without adding to the scheduling chain. */
        asm("nor %0,$0,%1" : "=r"(bits) : "r"(bits));
        s64 first = bits == 0;
        bool same = false;
        if (first) {
            /* matching device: keep the flag live so that its test stays apart from the branch. */
            asm("" : : "r"(first));
            same = equalHalf(c, d);
        }
        return same;
    }
};

/* Partial layout inferred from the calls. */
struct Player {
    s32 pad0;
    s32 id;
    s32 pad8[2];
    Name motion;
    u8 started;
};

extern "C" {
extern s8 D_0072D3C8;
extern Name D_00772030;
extern Name D_006DF1D0; /* closeMonkeyCamera */
extern Name D_006DF1F0; /* beginModelEvent */
extern Name D_006DF210; /* killPlayer */
extern Name D_006DF230; /* beginGetyou */
s32 func_00207AB4(s32, s32);
void func_0022E20C();
void func_0029D644(Name *);
void func_0029D6F0();
s32 func_0029D7E8();
void func_004D6118(Name *);
s32 func_004D6A7C(Player *self);
}

/* The current event name is cleared on first use. */
static inline Name &currentEvent()
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    return D_00772030;
}

static inline bool blocksMotion(Name event)
{
    return event.matches(D_006DF1D0) || event == D_006DF1F0 || event == D_006DF210 || event == D_006DF230;
}

s32 func_004D6A7C(Player *self)
{
    if (blocksMotion(currentEvent())) {
        if (func_0029D7E8())
            func_0029D6F0();
    } else if (!self->started) {
        func_0029D644(&self->motion);
        self->started = 1;
    }
    if (func_0029D7E8()) {
        func_0022E20C();
        return 0;
    }
    return func_00207AB4(self->id, 0);
}
