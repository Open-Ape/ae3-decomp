/* matching device: -fno-schedule-insns keeps the packed mask and key load interleaved. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* matching device: reduce a packed word comparison to one flag. */
static inline s32 Equal(u128 a, u128 b)
{
    s32 result;
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const
    {
        return Equal(a, rhs.a) && Equal(b, rhs.b);
    }
};

/* The entry layout is inferred from the key, enable test and name comparison. */
struct Entry {
    u128 key;
    u8 pad[0x44];
    s32 active;
    u32 gap;
    Name *name;
};
struct Filter { u128 pad, pattern; Entry *result; };
extern const Name D_006D0A50;

/* matching device: identify the nonzero bytes in the pattern. */
static inline bool Accept(u128 pattern, Entry *entry)
{
    u128 mask;
    asm volatile("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));

    u128 value = entry->key;
    /* matching device: issue the key load between the mask operations. */
    asm volatile("pceqb %0,%0,$0" : "+r"(mask) : "r"(value));
    u128 part = (u128)__builtin_mips5900_pand((v2di)value, (v2di)mask);
    /* matching device: compare in the original pattern register. */
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(part));
    s32 result;
    /* matching device: reduce the four word results to a single flag. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(pattern));
    return result;
}

extern "C" void func_0018B40C(Filter *self, Entry *entry)
{
    /* matching device: preserve the pattern in t6 for the packed comparison. */
    register u128 pattern asm("t6") = self->pattern;
    if (Accept(pattern, entry) && entry->active && *entry->name == Name(D_006D0A50)) {
        self->result = entry;
    }
}
