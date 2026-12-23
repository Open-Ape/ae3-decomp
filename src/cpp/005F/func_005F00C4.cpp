#include "m2c_ee_packed.h"

/* The four word lanes of a and b are equal. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: keep the inversion and the final zero test together. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name { s128 lo, hi; };

/* The phone object of func_005F1378. Its role name selects the update. */
struct Self {
    u8 pad[0xC0];
    Name role;
    s32 is(const Name &key) const { return equal(role.lo, key.lo) && equal(role.hi, key.hi); }
    s32 kind() const;
};

extern "C" {
extern const char D_0071A3E8[], D_0071A3F8[]; /* receiver, transmitter */
void Octaword_fromText(Name *, const char *);
void func_005F103C(Self *);
void func_005F1378(Self *);
}

/* 1 for a receiver, 0 for a transmitter. The original reads the result before it is set when the role is neither. */
inline s32 Self::kind() const
{
    s32 result;
    Name key;
    if (Octaword_fromText(&key, D_0071A3E8), is(key))
        result = 1;
    else if (Octaword_fromText(&key, D_0071A3F8), is(key))
        result = 0;
    return result;
}

extern "C" void func_005F00C4(Self *self)
{
    if (self->kind() == 0)
        func_005F103C(self);
    else if (self->kind() == 1)
        func_005F1378(self);
}
