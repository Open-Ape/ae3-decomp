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
extern Name D_006D56F0, D_006D5710, D_006D5730;
extern char D_006D5560[];
void *func_00181858(const Name *);
s32 func_001C8258();
s32 func_00246F88(void *, s32);
s32 func_001C8214(u8 **, const Name &);
void func_001B992C(void *, s32, const Name &, const Name &, const s128 &, const s128 &, const s128 &);
}

struct Pose001B46FC {
    u8 pad[0x40];
    s128 a, b;
    u8 gap[0x20];
    s128 c;
};

/* Field names are inferred from command arguments and store offsets. */
struct Model001B46FC {
    u8 pad[0x14];
    s32 handle;
    u8 gap[0x2C - 0x18];
    s32 second;
    u8 gap2[4];
    void *first;
    Pose001B46FC *pose;
    u8 gap3[0x6EC - 0x3C];
    u8 enabled;
    s32 count;
    u8 rest[0xF10 - 0x6F4];
    u8 left[0x60], right[0x60];
};

struct Owner001B46FC {
    void *vtable;
    Model001B46FC *state;
};

extern "C" void func_001B46FC(Owner001B46FC *self, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected, other;
    expected = D_006D56F0;
    if (key == expected) {
        Model001B46FC *model = self->state;
        Octaword_fromText(&other, args[1]);
        model->first = func_00181858(&other);
        return;
    }
    other = D_006D5710;
    if (key == other) {
        s32 table = func_00246F88(D_006D5560, func_001C8258());
        Model001B46FC *model = self->state;
        Octaword_fromText(&expected, args[1]);
        model->second = func_001C8214((u8 **)table, expected);
        return;
    }
    other = D_006D5730;
    if (key == other && self->state->enabled) {
        Name local;
        Pose001B46FC *pose = self->state->pose;
        s128 left[3] = { pose->c, pose->b, pose->a };
        Octaword_fromText(&local, args[1]);
        Octaword_fromText(&expected, args[1]);
        func_001B992C(self->state->left, self->state->handle, local, expected, left[2], left[1], left[0]);
        pose = self->state->pose;
        s128 right[3] = { pose->c, pose->b, pose->a };
        Octaword_fromText(&local, args[2]);
        Octaword_fromText(&expected, args[2]);
        func_001B992C(self->state->right, self->state->handle, local, expected, right[2], right[1], right[0]);
        self->state->count += 2;
    }
}
