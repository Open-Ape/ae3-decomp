#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
extern const char D_00713970[], D_00713988[];
s32 snprintf(char *, u32, const char *, ...);

/* matching device: extract and sign-extend the packed float lanes in integer registers. */
static inline s128 rotate(s128 v)
{
    return (s128)__builtin_mips5900_prot3w((v4si)v);
}

static inline s128 high(s128 v)
{
    return (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
}

static inline s32 low(s128 v)
{
    s32 x;
    __asm__("sll %0, %1, 0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 lane(s128 v)
{
    union { s32 bits; f32 value; } x;
    x.bits = low(v);
    return x.value;
}

/* Writes a vector as text into a buffer of 64 characters, short or in exponent form; probably the constructor copy for
 * derived classes. */
s32 VectorText_construct_base(char *dst, s128 v, u8 flag)
{
    if (flag)
        return snprintf(dst, 64, D_00713970, lane(v), lane(rotate(v)), lane(high(v)), lane(rotate(high(v))));
    else
        return snprintf(dst, 64, D_00713988, lane(v), lane(rotate(v)), lane(high(v)), lane(rotate(high(v))));
}
