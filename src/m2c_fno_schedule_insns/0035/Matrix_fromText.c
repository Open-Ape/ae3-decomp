/* matching device: -Os -G0 -fno-schedule-insns for instruction scheduling. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

s32 isspace(s32);
f64 atof(const char *);

static inline Words Pack(f32 a, f32 b)
{
    Words pair;
    /* matching device: pair the two floating-point words without conversion. */
    asm("ppacw %0,%2,%1" : "=r"(pair) : "r"(a), "r"(b));
    return pair;
}

/* matching device: form each row from two packed pairs. */
static inline Words Row(const f32 *p)
{
    Words lo = Pack(p[0], p[1]);
    Words hi = Pack(p[2], p[3]);
    return __builtin_mips5900_ppacw(hi, lo);
}

/* matching device: keep the signed byte separate from the isspace argument. */
static inline s32 ReadChar(const char *p)
{
    register s32 c asm("t7") = *p;
    asm("" : "+r"(c));
    return c;
}

/* Reads the 16 numbers of a 4x4 matrix from a text, row by row. */
void Matrix_fromText(Words *out, const char *p)
{
    f32 values[16];
    s32 i;
    for (i = 0; i < 16; i++) {
skip:
        if (isspace(*p)) {
            ++p;
            goto skip;
        }
        values[i] = (f32)atof(p);
        s32 c;
        while ((c = ReadChar(p)) != 0 && !isspace(c))
            ++p;
    }
    Words a = Row(values);
    Words b = Row(values + 4);
    Words c = Row(values + 8);
    Words d = Row(values + 12);
    out[3] = d;
    out[0] = a;
    out[1] = b;
    out[2] = c;
}
