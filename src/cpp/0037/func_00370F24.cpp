#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack scalar words without widening them first */
static inline v4si Pack(u32 high, u32 low)
{
    v4si v;
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(high), "r"(low));
    return v;
}

struct Key {
    v4si a, b;
    Key(v4si x, v4si y) : a(x), b(y) {}
    Key &operator=(const Key &k) { a = k.a; b = k.b; return *this; }
};

extern "C" const char *func_00370CF8(const char *, void *);
extern "C" const char *func_00370DEC(const char *, u32 *);

extern "C" const char *func_00370F24(const char *p, void *name, Key *out)
{
    v4si words[2];
    p = func_00370CF8(p, name);
    if (!p)
        return 0;
    for (s32 i = 0; i < 2; ++i) {
        u32 x, y, z, w;
        if (!(p = func_00370DEC(p, &x)) ||
            !(p = func_00370DEC(p, &y)) ||
            !(p = func_00370DEC(p, &z)) ||
            !(p = func_00370DEC(p, &w)))
            goto fail;
        v4si lo = Pack(y, x);
        /* matching device: preserve the neighboring load and store order. */
        __asm__("" : "+r"(lo));
        /* matching device: keep the upper words in stack order before packing. */
        u32 zz;
        u32 ww;
        asm ("lw %0,%2\n\tlw %1,%3" : "=r"(zz), "=r"(ww) : "m"(z), "m"(w), "r"(lo));
        v4si hi = Pack(ww, zz);
        words[i] = __builtin_mips5900_ppacw(hi, lo);
    }
    *out = Key(words[0], words[1]);
    return p;
fail:
    return 0;
}
