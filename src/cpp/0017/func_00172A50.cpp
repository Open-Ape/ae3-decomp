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

struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

/* Inferred from the two receivers selected by the name comparison. */
struct Receiver {
    u8 pad[8];
    void *fallback;
    void *selected;
};

extern "C" {
/* matching device: the returned name is written through an explicit pointer. */
void Octaword_fromText(Name *, const char *);
s32 func_004A0F80(void *, s32);
void func_00179E20(void *, s32, const char **);
extern const Name D_006CE5D0;
}

extern "C" void func_00172A50(Receiver *self, s32, s32 count, const char **args)
{
    Name name, expected;
    Octaword_fromText(&name, args[0]);
    expected = D_006CE5D0;
    if (name == expected)
        func_004A0F80(self->selected, 2);
    else
        func_00179E20(self->fallback, count, args);
}
