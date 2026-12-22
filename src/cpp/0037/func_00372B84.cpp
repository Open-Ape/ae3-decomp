#include "m2c_ee_packed.h"

/* The four word lanes of a and b are equal. */
static inline bool equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    /* matching device: keep the inverted mask in t7 so that the zero test stays separate from the branch. */
    register s32 flag asm("t7");
    /* matching device: invert the packed comparison in the register that receives the flag. */
    asm("nor %0,$0,%1" : "=r"(flag) : "r"(packed));
    flag = !flag;
    return flag;
}

/* The same test with its flag in t6. The last name test keeps its result in t7. */
static inline bool equalFirst(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    /* matching device: hold this flag in t6. */
    register s32 flag asm("t6");
    /* matching device: invert the packed comparison in the register that receives the flag. */
    asm("nor %0,$0,%1" : "=r"(flag) : "r"(packed));
    flag = !flag;
    return flag;
}

struct Name { s128 lo, hi; };

/* The object's own name and the name of its kind. Inferred from the comparisons. */
struct Self {
    u8 pad[0x70];
    Name name;
    Name kind;
    bool isKind(const Name &key) const { return equal(kind.lo, key.lo) && equal(kind.hi, key.hi); }
    bool isNamed(const Name &key) const { return equalFirst(name.lo, key.lo) && equal(name.hi, key.hi); }
};

extern "C" {
extern const Name D_007173F0, D_00717410, D_00717430, D_00717450;
s32 func_00236928();
s32 func_00236878();
}

static inline bool listed(const Self *self)
{
    Name a, b, c, d;
    bool result = false;
    if ((a = D_007173F0, self->isKind(a)) || (b = D_00717410, self->isKind(b)) || (c = D_00717430, self->isKind(c))
        || (d = D_00717450, self->isNamed(d)))
        result = true;
    return result;
}

/* True for three kinds and one named object while func_00236928 or func_00236878 holds. */
extern "C" s32 func_00372B84(Self *self)
{
    if ((func_00236928() || func_00236878()) && listed(self))
        return true;
    return false;
}
