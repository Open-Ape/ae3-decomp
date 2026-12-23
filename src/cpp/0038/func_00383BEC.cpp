#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const { return equalHalf(lo, other.lo) && equalHalf(hi, other.hi); }
};

enum State { Running, Waiting, Finished };

/* A list of sixteen named steps. A loop repeats the steps between loopStart and loopEnd. */
struct Script {
    u8 pad[0x28];
    s32 step;
    s32 state;
    const Name *lines[16];
    u8 entries[0x400];
    u8 looping;
    s32 loopCount;
    s32 loopStart;
    s32 loopEnd;
    void *target;
    s32 wait;

    s32 loop()
    {
        s32 jumped = 0;
        if (looping && (loopCount > 0 || loopCount == -1) && loopEnd == step) {
            loopCount -= loopCount > 0;
            if (loopCount) {
                step = loopStart;
                jumped = 1;
            } else {
                looping = 0;
                loopEnd = 0;
                loopStart = 0;
                loopCount = 0;
            }
        }
        return jumped;
    }
};

extern "C" {
extern const char D_0071CE00[], D_0071CE08[];
Name Octaword_fromText(const char *) throw();
s32 func_00383B6C(Script **, s32);
}

extern "C" s32 func_00383BEC(Script **self)
{
    if ((*self)->state == Finished)
        return 0;
    switch ((*self)->state) {
    case Running: {
        const Name *line = (*self)->lines[(*self)->step];
        if (*line == Octaword_fromText(D_0071CE00)) {
            (*self)->state = Finished;
        } else if (*line == Octaword_fromText(D_0071CE08)) {
        } else if ((*self)->target) {
            func_00383B6C(self, (*self)->step);
        }
        break;
    }
    case Waiting:
        if (--(*self)->wait <= 0)
            (*self)->state = Running;
        return (*self)->state != Finished;
    case Finished:
        return 0;
    }
    Script *script = *self;
    if (!script->loop())
        script->step++;
    if ((*self)->step >= 16)
        (*self)->state = Finished;
    return (*self)->state != Finished;
}
