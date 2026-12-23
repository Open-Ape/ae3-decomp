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

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 func_0018B020(const char *, void *);
f32 func_00428C18(const char *);
extern Name D_006D16D0, D_006D16F0, D_006D1710, D_006D1730;
struct Point { u8 pad[0x20]; s128 value; };
extern void *D_00649D60;
Point *func_0027240C(void *, Name *);
}

/* The argument conversions and stores suggest these state fields. */
struct State {
    u8 pad[0x3A0];
    s32 index;
    u8 data[0x720 - 0x3A4];
    s128 point;
    u8 gap[0x1C];
    u8 flag;
    u8 rest[0xF];
    f32 amount;
};
struct Owner { void *table; State *state; };

extern "C" void func_001911A8(Owner *self, s32 count, const char **args)
{
    Name key, expected, other;
    Octaword_fromText(&key, args[0]);
    expected = D_006D16D0;
    if (key == expected) {
        State *state = self->state;
        state->index = func_0018B020(args[1], state->data);
        return;
    }
    expected = D_006D16F0;
    if (key == expected) {
        State *state = self->state;
        state->amount = func_00428C18(args[1]);
        return;
    }
    expected = D_006D1710;
    if (key == expected) {
        self->state->flag = 1;
        return;
    }
    expected = D_006D1730;
    if (key == expected) {
        Octaword_fromText(&other, args[1]);
        Point *p = func_0027240C(D_00649D60, &other);
        self->state->point = p->value;
    }
}
