#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s32 Equal(s128 a, s128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: reduce the packed word comparisons. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

static inline s128 SetW(s128 p)
{
    Words hi;
    /* matching device: combine Z with the homogeneous coordinate. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(p));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)p);
}

static inline s32 Nonzero(s128 value)
{
    Words eq = __builtin_mips5900_pceqw((Words)value, (Words)(s128)0);
    s32 result;
    /* matching device: reduce the four zero comparisons. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(result) : "r"(eq));
    return result;
}

/* Both halves are compared with the current name. */
typedef struct { s128 a, b; } Name;
s32 *func_00271710(void);
Name *func_00207F78(void);
void func_00333760(Name *, s32);
Name *func_003714A0(Name *, s32 *, Name *);
s32 func_003447D4(s32);
void func_0033370C(Name *, s32);
void func_003337B4(Name *, s32);
s32 func_003713F8(void *, const Name *);
s32 func_0034485C(s32, s32, s128);

void func_00324930(void *self)
{
    s32 owner = M2C_FIELD(self, s32 *, 0x20);
    s32 i;
    for (i = 0; i < 2; i++) {
        Name name, value;
        s32 *table = func_00271710();
        Name *target = func_00207F78();
        func_00333760(&name, i);
        func_003714A0(&value, table, &name);
        s128 point = value.a;
        if (!Nonzero(point))
            continue;

        s32 slot = func_003447D4(i);
        func_0033370C(&name, i);
        func_003714A0(&value, table, &name);
        /* matching device: keep the two-part comparison in t5 and its low byte in t7. */
        register s32 equal asm("t5") = Equal(value.a, target->a) && Equal(value.b, target->b);
        register s32 match asm("t7") = (u8)equal;

        if (!match)
            continue;

        func_003337B4(&name, i);
        if (func_003713F8(table, &name) < 0)
            func_0034485C(owner, slot, SetW(point));
    }
}
