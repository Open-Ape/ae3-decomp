#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: reduce the four lane comparisons to one equality flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 a, b;
};

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

/* The two inputs to the name builder appear to be strings. */
struct Ids { const char *first, *second; };
struct Target { u8 pad[0x7A0]; Name name; };
struct Self { s32 pad0; Target *target; };

extern "C" {
extern const Name D_006D2600;
Name Octaword_fromText(const char *) throw();
}

static inline Name comparisonKey()
{
    Name key;
    /* matching device: use t7 for both address halves and a separate register for each load. */
    register unsigned p asm("t7");
    asm("lui %0,%%hi(D_006D2600)" : "=r"(p));
    u128 first;
    /* matching device: load the first half before completing the address. */
    asm("lq %0,%%lo(D_006D2600)(%1)" : "=&r"(first) : "r"(p));
    key.a = first;
    /* matching device: reuse the upper-address register for the completed pointer. */
    asm("addiu %0,%0,%%lo(D_006D2600)" : "+r"(p));
    u128 second;
    /* matching device: keep the destination distinct from the address register. */
    asm("lq %0,16(%1)" : "=&r"(second) : "r"(p));
    key.b = second;
    return key;
}

extern "C" void func_0019B1AC(Self *self, s32 mode, Ids *ids)
{
    Name current = Octaword_fromText(ids->first);
    Name key = comparisonKey();
    if (current == key && mode >= 2) {
        self->target->name = Octaword_fromText(ids->second);
    }
}
