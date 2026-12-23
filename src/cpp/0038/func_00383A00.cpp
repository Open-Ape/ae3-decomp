#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef long long Doubles __attribute__((vector_size(16)));

/* Each half of a name is compared as four packed words. */
static inline s64 equalLow(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    u64 n = ~bits;
    s64 result = 0;
    if (n == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

static inline s32 equalHigh(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask and keep the flag as a word. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const { return equalLow(lo, other.lo) && equalHigh(hi, other.hi); }
};

static inline f32 lowLane(u128 v)
{
    f32 f;
    /* matching device: read the low lane of a packed vector as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Vector {
    u128 q;

    f32 x() const { return lowLane(q); }
    f32 y() const { return lowLane((u128)__builtin_mips5900_prot3w((Words)q)); }
    f32 z() const { return lowLane((u128)__builtin_mips5900_pcpyud((Doubles)q, (Doubles)(u128)0)); }
};

/* The script that owns the line table; the offsets come from the stores below. */
struct Script {
    u8 pad0[0x2C];
    s32 state;
    u8 pad30[0x440];
    u8 looping;
    s32 loopCount;
    s32 loopStart;
    s32 loopEnd;
    void *target;
    s32 wait;
};

extern "C" {
extern const char D_0071CDF0[], D_0071CDF8[];
Name Octaword_fromText(const char *) throw();
}

/* Handles the two built-in commands: a wait and a loop. Returns 0 when the script has to wait. */
extern "C" s32 func_00383A00(Script **self, Name name, Vector value)
{
    Name waitName = Octaword_fromText(D_0071CDF0);
    if (name == waitName) {
        Script *script = *self;
        script->state = 1;
        script->wait = (s32)value.x();
        return 0;
    }
    Name loopName = Octaword_fromText(D_0071CDF8);
    if (name == loopName) {
        s32 count = (s32)value.x();
        s32 start = (s32)value.y();
        s32 end = (s32)value.z();
        Script *script = *self;
        script->looping = 1;
        script->loopCount = count;
        script->loopStart = start;
        script->loopEnd = end;
        return 1;
    }
    return 1;
}
