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
s128 func_0035A17C(const char *);
extern Name D_006CFE90, D_006CFEB0, D_006CFED0, D_006CFEF0;
struct Entry { u8 pad[0x20]; Name name; };
Entry *func_00181858(Name *);
}

/* Fields inferred from the table lookup and the two name assignments. */
struct State {
    void *table;
    Entry *entry;
    u8 pad[0x50 - 8];
    Name first, second;
    s128 value;
};
struct Owner { void *table; State *state; };

extern "C" void func_00183F00(Owner *self, s32 count, const char **args)
{
    Name key, expected, other;
    if (!count)
        return;
    Octaword_fromText(&key, args[0]);
    expected = D_006CFE90;
    if (key == expected) {
        State *state = self->state;
        Octaword_fromText(&other, args[1]);
        state->first = other;
        return;
    }
    other = D_006CFEB0;
    if (key == other) {
        self->state->value = func_0035A17C(args[1]);
        return;
    }
    other = D_006CFED0;
    if (key == other) {
        State *state = self->state;
        Octaword_fromText(&expected, args[1]);
        state->entry = func_00181858(&expected);
        self->state->first = self->state->entry->name;
        return;
    }
    other = D_006CFEF0;
    if (key == other) {
        State *state = self->state;
        Octaword_fromText(&expected, args[1]);
        state->second = expected;
    }
}
