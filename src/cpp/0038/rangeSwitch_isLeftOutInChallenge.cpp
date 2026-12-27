#include "m2c_ee_packed.h"
#include "name_compare.h"

/* The four word lanes of a and b are equal. */
static inline bool equal(s128 a, s128 b)
{
    u64 packed = equalWords(a, b);
    /* matching device: keep the inverted mask in t7 so that the zero test stays separate from the branch. */
    register u64 difference asm("t7");
    /* matching device: invert the packed comparison in the register that receives the flag. */
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(packed));
    register u64 wide asm("t7") = difference == 0;
    /* matching device: read the answer from t7 as it is; a conversion to s32 would cost an instruction. */
    register s32 flag asm("t7");
    return flag;
}

/* The same test with its flag in t6. The last name test keeps its result in t7. */
static inline bool equalFirst(s128 a, s128 b)
{
    u64 packed = equalWords(a, b);
    /* matching device: hold this flag in t6. */
    register u64 difference asm("t6");
    /* matching device: invert the packed comparison in the register that receives the flag. */
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(packed));
    register u64 wide asm("t6") = difference == 0;
    /* matching device: read the answer from t6 as it is; a conversion to s32 would cost an instruction. */
    register s32 flag asm("t6");
    return flag;
}

struct Name { s128 lo, hi; };

/* The object's own name and the name of its kind. Inferred from the comparisons. */
struct Self {
    u8 pad[0x20];
    Name name;
    u8 pad40[0x80];
    Name kind;
    bool isKind(const Name &key) const { return equal(kind.lo, key.lo) && equal(kind.hi, key.hi); }
    bool isNamed(const Name &key) const { return equalFirst(name.lo, key.lo) && equal(name.hi, key.hi); }
};

extern "C" {
extern const Name D_0071AFB0, D_0071AFD0, D_0071AFF0, D_0071B010;
s32 gameProgress_isSurvival();
s32 gameMode_isTimeAttack();
}

static inline bool listed(const Self *self)
{
    Name a, b, c, d;
    bool result = false;
    if ((a = D_0071AFB0, self->isKind(a)) || (b = D_0071AFD0, self->isKind(b)) || (c = D_0071AFF0, self->isKind(c))
        || (d = D_0071B010, self->isNamed(d)))
        result = true;
    return result;
}

/* True for three kinds and one named object while gameProgress_isSurvival or gameMode_isTimeAttack holds. */
extern "C" s32 rangeSwitch_isLeftOutInChallenge(Self *self)
{
    if ((gameProgress_isSurvival() || gameMode_isTimeAttack()) && listed(self))
        return true;
    return false;
}
