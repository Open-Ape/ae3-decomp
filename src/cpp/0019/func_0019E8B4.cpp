#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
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
    /* matching device: reduce the inverted mask to a zero test. */
    asm("sltiu %0,%1,1" : "=r"(eq) : "r"(n));
    return eq;
}

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
extern Name D_006D2AE0, D_006D2B00;
extern char D_006D2B20[];
void *func_001D0A14();
void *func_00246F88(const char *, void *);
s32 func_001D09D0(void *, Name *);
}

/* The two paths write an ID and a flag at separate offsets in the same state. */
struct Data { u8 pad[0x28]; s32 id; u8 gap[0x6FE - 0x2C]; u8 flag; };
struct Obj { u8 pad[4]; Data *state; };

extern "C" void func_0019E8B4(Obj *self, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name first;
    first = D_006D2AE0;
    if (key == first) {
        void *item = func_00246F88(D_006D2B20, func_001D0A14());
        Data *d = self->state;
        Name name;
        Octaword_fromText(&name, args[1]);
        d->id = func_001D09D0(item, &name);
    } else {
        Name second;
        s128 lo = D_006D2B00.lo;
        s128 hi = D_006D2B00.hi;
        second.lo = lo;
        s32 eq = equalLow(key.lo, lo);
        /* matching device: keep the high half live through the low comparison and store. */
        asm("" : "+r"(hi) : "r"(eq), "m"(second.lo));
        second.hi = hi;
        s32 equal = eq && equalHalf(key.hi, second.hi);
        if ((u8)equal)
            self->state->flag = 1;
    }
}
