#include "common.h"

typedef int Word4 __attribute__((vector_size(16)));
typedef short Half8 __attribute__((vector_size(16)));

s32 func_0021B404(void *, s32);
s128 func_0021B458(void *, s32);

/* Pack the four word comparisons into the low 64 bits. */
static inline u64 equalMask(s128 a, s128 b)
{
    Word4 eq = __builtin_mips5900_pceqw((Word4)a, (Word4)b);
    s128 value = (s128)eq;
    Half8 h = __builtin_mips5900_ppach((Half8)(s128)0, (Half8)value);
    s128 packed = (s128)h;
    return packed;
}

static inline s32 differs(u64 bits)
{
    s32 r;
    /* matching device: keep the inverted mask and unsigned test together. */
    __asm__("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(r) : "r"(bits));
    return r;
}

static inline s32 different(s128 a, s128 b)
{
    return differs(equalMask(a, b));
}

static inline s32 testFirst(s128 a, s128 b)
{
    u64 bits = equalMask(a, b);
    s32 r;
    u64 inv;
    /* matching device: keep the 64-bit inverse live across the scheduling boundary. */
    asm("nor %0,$0,%1" : "=r"(inv) : "r"(bits));
    /* matching device: reserve a0 until the first mask is tested. */
    asm("sltu %0,$0,%1" : "=r"(r) : "r"(inv) : "a0");
    return r;
}

static inline s32 initial(s128 a, s128 b)
{
    u64 bits = equalMask(a, b);
    s32 r;
    u64 inv;
    /* matching device: allow the next call arguments between the two tests. */
    asm("nor %0,$0,%1" : "=r"(inv) : "r"(bits) : "a1", "a0");
    /* matching device: test the full 64-bit inverse for a nonzero value. */
    asm("sltu %0,$0,%1" : "=r"(r) : "r"(inv));
    return r;
}

/* Select the two entries left after excluding the first unshared entry. */
void func_0021B508(void *self, s32 index, s128 *u, s128 *v)
{
    void *other = (void *)func_0021B404(self, index);
    s128 a = func_0021B458(other, 0);
    s128 b = func_0021B458(other, 1);
    s128 c = func_0021B458(other, 2);
    s128 p = func_0021B458(self, 0);
    if (initial(p, a) && different(p, b) && different(p, c)) {
        *u = func_0021B458(self, 1);
        *v = func_0021B458(self, 2);
        return;
    }
    p = func_0021B458(self, 1);

    Word4 eq = __builtin_mips5900_pceqw((Word4)p, (Word4)b);
    s32 first = testFirst(p, a);
    Half8 packed;
    /* matching device: set up the receiver before packing the second mask.
       The early clobber keeps the receiver distinct from the mask input. */
    register void *receiver asm("a0");
    asm("move %0,%2\n\tppach %1,$0,%3"
        : "=&r"(receiver), "=r"(packed) : "r"(self), "r"(eq), "r"(first) : "a1");
    s128 all = (s128)packed;
    if (first && differs(all) && different(p, c)) {
        *u = func_0021B458(receiver, 0);
        *v = func_0021B458(self, 2);
    } else {
        *u = func_0021B458(receiver, 0);
        *v = func_0021B458(self, 1);
    }
}
