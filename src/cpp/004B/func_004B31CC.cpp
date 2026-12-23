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
    u8 data[0x8C4 - 0xA0];
    s32 result;
    u8 pad8C8[0xAB8 - 0x8C8];
    s32 *items;
    s32 count;
};

struct Self { void *vt; Actor *actor; };
}

struct UnkHolder0027240C { u8 *unk0; };

extern "C" {
void Octaword_fromText(Name *, const char *);
extern const Name D_006CFB60, D_006CFB80, D_006CFBA0, D_006CFBC0;
s32 *func_0018B020(const char *, s32 *);
s128 func_0035A17C(const char *);
void func_00196A8C(void *, const s128 *);
extern UnkHolder0027240C *D_00649D60;
void func_00196B10(void *, const Name &);
s32 func_0027240C(UnkHolder0027240C *, const Name &);
}

extern "C" void func_004B31CC(Self *self, s32, const char **argv)
{
    Name key;
    Octaword_fromText(&key, argv[0]);
    Name first, other;
    first = D_006CFB60;
    if (key == first) {
        Name *dest = &other;
        /* matching device: set up the text argument in a1 before fetching the actor. */
        register const char *text asm("a1") = argv[1];
        /* matching device: delay the actor load until the destination is available. */
        asm("" : "+r"(self) : "r"(dest));
        Actor *actor = self->actor;
        Octaword_fromText(dest, text);
        /* matching device: order the two argument moves so the name goes in the call delay slot. */
        while (0) {}
        func_00196B10(actor->data, other);
        return;
    }

    other = D_006CFB80;
    if (key == other) {
        Actor *actor = self->actor;
        Octaword_fromText(&first, argv[1]);
        actor->result = func_0027240C(D_00649D60, first);
        return;
    }
    other = D_006CFBA0;
    if (key == other) {
        if (!self->actor->items) {
            s32 count;
            s32 *items = func_0018B020(argv[1], &count);
            Actor *actor = self->actor;
            /* The lookup can leave the count untouched on a cache hit. Copy its storage as is. */
            __builtin_memcpy(&actor->count, &count, sizeof(count));
            actor->items = items;
        }
        return;
    }
    other = D_006CFBC0;
    if (key == other) {
        Actor *actor = self->actor;
        s128 value = func_0035A17C(argv[1]);
        func_00196A8C(actor->data, &value);
    }
}
