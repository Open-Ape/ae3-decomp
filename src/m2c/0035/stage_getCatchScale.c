#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));
typedef struct { Words lo, hi; } Name;

extern Words D_00713000;
void *stage_getAreaName(void);
s32 stage_isSpecter(void);

static inline Words ZeroBytes(Words v)
{
    Words r;
    /* matching device: compare the packed bytes with the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Only the nonzero bytes of the pattern participate in the comparison. */
static inline s32 Matches(Words value, Words pattern)
{
    /* matching device: keep the pattern in t7 through both byte comparisons. */
    register Words name asm("t7") = pattern;
    Words mask = ZeroBytes(ZeroBytes(name));
    /* matching device: mask the key in place. */
    register Words selected asm("t5") = (Words)__builtin_mips5900_pand((Pair)value, (Pair)mask);
    Words eq = __builtin_mips5900_pceqw(selected, name);
    s32 r;
    /* matching device: reduce the four equality masks to a boolean. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

/* Returns a scale for net and burst effects in boss and Specter areas, defaulting to one elsewhere. */
f32 stage_getCatchScale(void)
{
    Name key = *(Name *)stage_getAreaName();
    f32 result = 1.0f;

    if (stage_isSpecter() || Matches(key.lo, D_00713000)) {
        s8 code = ((s8 *)&key)[4];
        result = 3.0f;
        if (code != '3') {
            if (code == '2' || code == '5')
                result = 2.0f;
            else
                result = 1.4f;
        }
    }
    return result;
}
