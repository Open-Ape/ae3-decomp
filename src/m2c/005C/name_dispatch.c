/* matching device: sltu asm, register pin a1, empty asm barrier */
#include "m2c_ee_packed.h"

typedef struct { s128 lo, hi; } Name;

static inline int wordEqual(s128 a, s128 b)
{
    s64 same = m2c_ee_eq128(a, b);
    int result;
    __asm__("sltu %0, $0, %1" : "=r"(result) : "r"(same));
    return result;
}

typedef struct { char pad[0x14]; struct Owner *owner; } VBrokenState;
typedef struct Owner { char pad[0x440]; Name key; } Owner;
void func_005C2650(void *, void *);
void func_005C2A40(void *, void *);

void VBrokenState_onFirstPreDraw(VBrokenState *self)
{
    Owner *owner = self->owner;
    register void *request asm("a1") = (char *)self + 0x48;
    __asm__("" : "+r"(request));
    int hit = 0;
    if (m2c_ee_eq128(owner->key.lo, 0))
        hit = wordEqual(owner->key.hi, 0);
    int test = 1 ^ hit;

    if (test)
        func_005C2650(owner, request);
    else
        func_005C2A40(owner, request);
}
