#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

static inline s32 equalLow(s128 a, s128 b)
{
    /* matching device: keep the compare and pack together for the second key. */
    s128 packed;
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0"
        : "=r"(packed) : "r"(a), "r"(b));
    /* matching device: schedule the mask inversion and zero test separately. */
    u64 n;
    asm("nor %0,$0,%1" : "=r"(n) : "r"(packed));
    s32 eq;
    asm("sltiu %0,%1,1" : "=r"(eq) : "r"(n));
    return eq;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const
    {
        return equalHalf(lo, n.lo) && equalHalf(hi, n.hi);
    }
};

namespace {
/* Layout inferred from the subobject address and the result store. */
struct Actor {
    u8 pad0[0xA0];
    u8 data[0x96C - 0xA0];
    s32 result;
};

struct Self { void *vt; Actor *actor; };
}

struct UnkHolder0027240C { u8 *unk0; };

extern "C" {
void Octaword_fromText(Name *, const char *);
extern const Name D_006CFAD0, D_006CFAF0;
extern UnkHolder0027240C *D_00649D60;
void func_00194FCC(void *, const Name &);
s32 func_0027240C(UnkHolder0027240C *, const Name &);
}

extern "C" void func_004B2B5C(Self *self, s32, const char **argv)
{
    Name key;
    Octaword_fromText(&key, argv[0]);
    Name first, other;
    first = D_006CFAD0;
    if (key == first) {
        Name *dest = &other;
        /* matching device: set up the text argument in a1 before fetching the actor. */
        register const char *text asm("a1") = argv[1];
        /* matching device: delay the actor load until the destination is available. */
        asm("" : "+r"(self) : "r"(dest));
        Actor *actor = self->actor;
        Octaword_fromText(dest, text);
        /* matching device: prevent an extra epilogue restore on the second test. */
        while (0) {}
        func_00194FCC(actor->data, other);
        return;
    }

    s128 lo = D_006CFAF0.lo;
    s128 hi = D_006CFAF0.hi;
    other.lo = lo;
    s32 eq = equalLow(key.lo, lo);
    /* matching device: keep the high half live through the low comparison and store. */
    asm("" : "+r"(hi) : "r"(eq), "m"(other.lo));
    other.hi = hi;
    s32 equal = eq && equalHalf(key.hi, other.hi);
    if ((u8)equal) {
        Actor *actor = self->actor;
        Octaword_fromText(&first, argv[1]);
        actor->result = func_0027240C(D_00649D60, first);
    }
}
