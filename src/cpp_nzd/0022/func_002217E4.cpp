#include "common.h"

/* The lookup keys are two quadwords. Table entries are 0x40 bytes apart. */
struct Name { s128 lo, hi; };
struct Stage { Name name; u8 pad20[0x20]; };

extern "C" {
extern Name D_006E4930, D_006E4950, D_006E4970, D_006E4990;
extern Stage *D_00691FD8;
s32 func_00236908();
s32 func_00290EC4(Name *);
s32 func_00221768();
s32 func_0025C9E0(void *, u8);
s32 func_0025C8D0(void *, u8);
s32 func_0044BDD8(s128, s128);
}

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

static inline bool matches(const Name &value, const Name &key)
{
    s128 mask, pattern = key.lo;
    /* matching device: expand the nonzero bytes of the key into a mask. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    v2di low = __builtin_mips5900_pand((v2di)value.lo, (v2di)mask);
    v4si eq = __builtin_mips5900_pceqw((v4si)low, (v4si)pattern);
    s32 same;
    /* matching device: reduce the four equal-word flags to a single bit. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same && func_0044BDD8(value.hi, key.hi);
}

/* matching device: unchecked division for the two group percentages. */
extern "C" s32 func_002217E4()
{
    /* matching device: retain the group counters across both lookup calls. */
    register s32 normal asm("s5") = 0;
    s32 special = 0;
    s32 normalDone = 0;
    s32 specialDone = 0;
    s32 replay = func_00236908();
    Name key = D_006E4930;
    s32 first = func_00290EC4(&key);
    key = D_006E4950;
    s32 last = func_00290EC4(&key);
    s32 current = func_00221768();

    for (s32 i = first; i <= last; ++i) {
        Stage *stage = &D_00691FD8[i];
        s32 done = i < current;
        if (replay)
            done = func_0025C9E0(stage, 1) <= func_0025C8D0(stage, 1);
        key = D_006E4970;
        bool isNormal = !matches(stage->name, key);
        if (isNormal) {
            ++normal;
            if (done)
                ++normalDone;
        } else {
            specialDone += done;
            ++special;
        }
    }

    s32 score;
    if (!replay) {
        score = 20 * normalDone / normal;
        score += 6 * specialDone / special;
    } else {
        score = 10 * normalDone / normal + 29;
        score += 3 * specialDone / special;
        key = D_006E4990;
        if (func_0025C8D0(&key, 0))
            score += 3;
    }
    return score;
}
