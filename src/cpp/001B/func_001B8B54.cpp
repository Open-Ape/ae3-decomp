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

struct Key {
    s128 lo, hi;
    bool operator==(const Key &n) const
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
void Octaword_fromText(Key *, const char *);
extern const char D_006D59D0[], D_006D59D8[];
extern const Key D_006D5E30;
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
void func_0017D1F0(void *, s32, const char *, s32, s32);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
}

struct Owner {
    u8 pad[0x10];
    s32 id;
    u8 pad14[0x400 - 0x14];
    u8 state[4];
};

struct Object { u8 pad[4]; Owner *owner; };

extern "C" void func_001B8B54(Object *self, s32, s32, const char **args)
{
    Key name, expected;
    Octaword_fromText(&name, args[0]);
    expected = D_006D5E30;
    if (name == expected) {
        if (!strcmp(args[2], D_006D59D0)) {
            s32 value = atoi(args[4]);
            Owner *owner = self->owner;
            func_0017D1F0(owner->state, owner->id, args[3], value, 0);
        } else if (!strcmp(args[2], D_006D59D8)) {
            func_0017DA00(self->owner->state, 1);
            func_0017DA10(self->owner->state, atoff(args[3]));
        }
    }
}
