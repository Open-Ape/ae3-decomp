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
s32 atoi(const char *);
extern Name D_006D3C90, D_006D3CB0, D_006D3CD0;
u128 func_0035A17C(const char *);
}

/* Field names are inferred from command arguments and store offsets. */
struct Model001A85C8 {
    u8 pad[0x8B0];
    s32 first, second;
    u8 gap[8];
    u128 value;
    Name name;
    u8 rest[0xAA0 - 0x8F0];
    Name start, end;
};

struct Owner001A85C8 {
    void *vtable;
    Model001A85C8 *state;
};

extern "C" void func_001A85C8(Owner001A85C8 *self, s32 count, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected, other;
    expected = D_006D3C90;
    if (key == expected) {
        self->state->value = func_0035A17C(args[1]);
        self->state->first = atoi(args[2]);
        self->state->second = atoi(args[3]);
        return;
    }
    expected = D_006D3CB0;
    if (key == expected) {
        Model001A85C8 *model = self->state;
        Octaword_fromText(&other, args[1]);
        model->name = other;
        return;
    }
    other = D_006D3CD0;
    if (key == other) {
        {
            Model001A85C8 *model = self->state;
            Octaword_fromText(&expected, args[1]);
            model->start = expected;
        }
        if (count >= 3) {
            Model001A85C8 *model = self->state;
            Octaword_fromText(&expected, args[2]);
            model->end = expected;
        } else {
            Model001A85C8 *model = self->state;
            Octaword_fromText(&expected, args[1]);
            model->end = expected;
        }
    }
}
