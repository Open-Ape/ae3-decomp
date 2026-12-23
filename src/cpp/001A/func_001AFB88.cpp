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
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
extern Name D_006D4B00, D_006D4B20;
extern char D_006D4B40[], D_006D4B48[];
void func_0017D1F0(void *, void *, const char *, void *, s32);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
void func_001B010C(void *, void *);
}

struct Item001AFB88 {
    u8 pad[0xD0];
};

/* Field names are inferred from command arguments and store offsets. */
struct Model001AFB88 {
    u8 pad[0x10];
    u8 receiver[0x24];
    void *model;
    u8 gap[0x700 - 0x38];
    void *target;
    u8 gap704[0x1C];
    Item001AFB88 items[];
};

struct Owner001AFB88 {
    void *vtable;
    Model001AFB88 *state;
};

extern "C" void func_001AFB88(Owner001AFB88 *owner, s32, s32, const char **args)
{
    /* matching device: keep the owner in s3 across the command lookups. */
    register Owner001AFB88 *self asm("s3") = owner;
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected;
    expected = D_006D4B00;
    if (key == expected) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D4B40)) {
            s32 value = atoi(args[4]);
            func_0017D1F0(&self->state->items[index], self->state->model, args[3], (void *)value, 0);
        } else if (!strcmp(args[2], D_006D4B48)) {
            func_0017DA00(&self->state->items[index], 1);
            func_0017DA10(&self->state->items[index], atoff(args[3]));
        }
        return;
    }
    expected = D_006D4B20;
    if (key == expected) {
        func_001B010C(self->state->receiver, self->state->target);
    }
}
