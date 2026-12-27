#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline v8hi compareWords(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    return __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)t);
}

static inline s32 equalHalf(u128 a, u128 b)
{
    v8hi p = compareWords(a, b);
    u128 bits = (u128)p;
    s32 r;
    u64 n = ~(u64)bits;
    /* matching device: test all packed comparisons without branching. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

/* Two quadwords form one name, as in soundFilter_isLaserSound. */
struct Name { u128 a, b; };
extern s32 D_006980F8;
extern const Name D_00714B20;

/* Keeps the antenna mark sound silent in the first six frames after the sounds of a stage were chosen. */
extern "C" bool soundFilter_isBlockedAtStart(const Name &name)
{
    Name n = name;
    if (D_006980F8 >= 6)
        return false;
    Name copy;
    /* matching device: keep the symbol base in t6 through the low load. */
    register const Name *key asm("t6");
    /* matching device: start both address calculations from the same upper half. */
    asm("lui %0,%%hi(D_00714B20)" : "=r"(key));
    /* matching device: use the same high half for both halves of the name. */
    register u128 low asm("t5");
    /* matching device: load the first quadword before completing the pointer. */
    asm volatile("lq %0,%%lo(D_00714B20)(%1)" : "=r"(low) : "r"(key));
    /* matching device: finish the address after loading the first quadword. */
    asm("addiu %0,%0,%%lo(D_00714B20)" : "+r"(key) : "r"(low));
    u128 high = key->b;
    u128 p;
    /* matching device: pack the low comparison before the two local stores. */
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0" : "=r"(p) : "r"(n.a), "r"(low));
    /* matching device: retain the low half through the packed comparison. */
    asm("" : "+r"(low) : "r"(p));
    copy.a = low;
    copy.b = high;

    u64 mask;
    /* matching device: defer inversion until the second quadword is available. */
    asm("nor %0,$0,%1" : "=r"(mask) : "r"(p), "r"(high));
    s32 eq;
    /* matching device: test the packed low half. */
    asm("sltiu %0,%1,1" : "=r"(eq) : "r"(mask));
    return eq && equalHalf(n.b, copy.b);
}
