#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const
    {
        return equalHalf(lo, other.lo) && equalHalf(hi, other.hi);
    }
};

/* matching device: scope the first key copy across the final short-circuit test. */
struct TempName : Name {
    TempName(const Name &name) : Name(name) {}
    ~TempName() {}
};

/* Stage names and the entry pointer follow the lookups in the mode branches. */
struct Stage { Name key; Name *name; };
struct Entry { u8 pad[0x68]; Stage *stage; };

extern "C" {
extern const Name D_006DF340, D_006DF360, D_006DF380, D_006DF3A0;
extern const Name D_006DF3C0, D_006DF3E0, D_006DF400, D_006DF420;
extern const Name D_006DF440, D_006DF460, D_006DF480, D_006DF4A0;
extern const Name D_006DF4C0, D_006DF4E0, D_006DF500, D_006DF520;
void *func_002716BC();
s32 func_00207F84();
void *func_0022D2B4(Name *, s32);
s32 func_00236634();
void func_00270DA8();
void *func_0020C2F4(Name *, s32);
Name *func_003714A0(Name *, void *, const Name &);
Stage *func_00290E3C(const Name *);
void *func_0022051C(Name *, s32);
Name *func_00207F78();
Entry *func_00290F68(const Name *);
void *func_0021AEC0(const Name &, s32, s32);
void *func_0022C678(const Name *);
}

extern "C" void *func_004D7780()
{
    Name key, current, first, second, third;
    void *table = func_002716BC();
    if (func_00207F84()) {
        key = D_006DF340;
        return func_0022D2B4(&key, 0);
    }

    s32 mode = func_00236634();
    if (mode == 2) {
        func_00270DA8();
        key = D_006DF360;
        return func_0020C2F4(&key, 0);
    }
    if (mode == 1) {
        func_00270DA8();
        current = D_006DF380;
        func_003714A0(&key, table, current);
        return func_0022051C(func_00290E3C(&key)->name, 0);
    }
    if (mode == 4) {
        func_00270DA8();
        current = D_006DF3A0;
        return func_0020C2F4(&current, 0);
    }

    Stage *stage = func_00290F68(func_00207F78())->stage;
    if (mode != 3) {
        key = D_006DF3C0;
        func_003714A0(&current, table, key);
        if (current == stage->key) {
            if (current == (key = D_006DF3E0))
                return func_0021AEC0(first = D_006DF400, 0, 0);
            if (current == (first = D_006DF420))
                return func_0021AEC0(second = D_006DF440, 0, 0);
            if (current == (second = D_006DF460))
                return func_0021AEC0(third = D_006DF480, 0, 0);
            if (current == (third = D_006DF4A0)) {
                Name fourth = D_006DF4C0;
                return func_0021AEC0(fourth, 0, 0);
            }
        }
        if (current == TempName(D_006DF4E0) && stage->key == (third = D_006DF500))
            return func_0021AEC0(second = D_006DF520, 0, 0);
    }
    return func_0022C678(&stage->key);
}
