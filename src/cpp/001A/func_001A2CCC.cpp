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
extern Name D_006D3360, D_006D3380;
extern char D_006D33A0[], D_006D33A8[], D_006D33B0[], D_006D33B8[];
void func_0017D1F0(void *, void *, const char *, void *, s32);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
void func_00239624(void *);
s32 func_0018B5E8(void *, s32);
}

struct Item001A2CCC {
    u8 pad[0xA0];
    u8 field[0x30];
};

/* Field names are inferred from command arguments and store offsets. */
struct Model001A2CCC {
    u8 pad[0x20];
    void *model;
    u8 gap[0x638 - 0x24];
    u8 first[0x18], second[0x7C0 - 0x650];
    Item001A2CCC items[];
};

struct Owner001A2CCC {
    void *vtable;
    Model001A2CCC *state;
};

extern "C" void func_001A2CCC(Owner001A2CCC *self, s32, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected;
    expected = D_006D3360;
    if (key == expected) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D33A0)) {
            s32 value = atoi(args[4]);
            func_0017D1F0(&self->state->items[index], self->state->model, args[3], (void *)value, 0);
        } else if (!strcmp(args[2], D_006D33A8)) {
            func_0017DA00(&self->state->items[index], 1);
            func_0017DA10(&self->state->items[index], atoff(args[3]));
            func_00239624(self->state->items[index].field);
        }
        return;
    }
    expected = D_006D3380;
    if (key == expected) {
        if (!strcmp(args[1], D_006D33B0))
            func_0018B5E8(self->state->second, 3);
        else if (!strcmp(args[1], D_006D33B8))
            func_0018B5E8(self->state->first, 2);
    }
}
