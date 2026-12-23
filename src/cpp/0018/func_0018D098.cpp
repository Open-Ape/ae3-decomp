#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 n = ~(u64)full;
    s32 result;
    /* matching device: test the full 64-bit mask and keep t6 free until the test completes. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n) : "t6");
    return result;
}

static inline s32 equalLow(s128 a, s128 b)
{
    /* matching device: keep the compare and pack together for the second key. */
    s128 packed;
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0"
        : "=r"(packed) : "r"(a), "r"(b));
    /* matching device: schedule the mask inversion and zero test separately. */
    u64 n;
    asm("nor %0,$0,%1" : "=r"(n) : "r"(packed));
    s32 eq;
    /* matching device: test all 64 bits before the high comparison. */
    asm("sltiu %0,%1,1" : "=r"(eq) : "r"(n));
    return eq;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const
    {
        s32 low = equalHalf(lo, n.lo);
        /* matching device: clear t6 in the branch delay slot. */
        register s32 match asm("t6") = 0;
        if (low) {
            /* matching device: the upper mask and the Boolean result use distinct registers. */
            asm("sltu %0,$0,%1" : "=&r"(match) : "r"(equalHalf(hi, n.hi)));
        }
        /* matching device: retain the full result across the byte conversion. */
        s32 flag = (u8)match;
        asm("" : "+r"(flag) : "r"(match));
        return flag;
    }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
extern Name D_006D0E10, D_006D0E30;
struct Point { u8 pad[0x20]; s128 value; };
extern void *D_00649D60;
Point *func_0027240C(void *, Name *);
}

/* The argument conversions and stores suggest these state fields. */
struct State {
    u8 pad[0x7A0];
    s128 point;
    u8 gap[0xC];
    u8 flag;
};
struct Owner { void *table; State *state; };

extern "C" void func_0018D098(Owner *self, s32 count, const char **args)
{
    Name key, expected, other;
    Octaword_fromText(&key, args[0]);
    expected = D_006D0E10;
    if (key == expected) {
        self->state->flag = 1;
        return;
    }
    s128 lo = D_006D0E30.lo;
    s128 hi = D_006D0E30.hi;
    expected.lo = lo;
    s32 eq = equalLow(key.lo, lo);
    /* matching device: keep the high half live through the low comparison and store. */
    asm("" : "+r"(hi) : "r"(eq), "m"(expected.lo));
    expected.hi = hi;
    s32 equal = eq && equalHalf(key.hi, expected.hi);
    if ((u8)equal) {
        Octaword_fromText(&other, args[1]);
        Point *p = func_0027240C(D_00649D60, &other);
        self->state->point = p->value;
    }
}
