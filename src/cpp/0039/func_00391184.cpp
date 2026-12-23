#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
extern Name D_00699DF0;
extern v4si D_00699DC0;
Name Octaword_fromText(const char *s) throw();
}

extern "C" void func_00391184(f32 x)
{
    f32 t = 1.0f - x;
    f32 t2 = t * t;
    t = t2 * t2;
    if (D_00699DF0 == Octaword_fromText("zero") || D_00699DF0 == Octaword_fromText("travel")) {
        D_00699DC0 = Vec4(0.0f, t * 2.0f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("boss1")) {
        D_00699DC0 = Vec4(0.0f, t * 1.8f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("boss2")) {
        D_00699DC0 = Vec4(0.0f, t * -4.5f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("boss3")) {
        D_00699DC0 = Vec4(0.0f, t * -4.5f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("boss4")) {
        D_00699DC0 = Vec4(0.0f, t * 2.5f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("boss5")) {
        D_00699DC0 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("boss6")) {
        D_00699DC0 = Vec4(0.0f, t * 4.0f, 0.0f, 0.0f);
    } else if (D_00699DF0 == Octaword_fromText("specter1") || D_00699DF0 == Octaword_fromText("specter1")) {
        D_00699DC0 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        D_00699DC0 = Vec4(0.0f, t * -2.5f, 0.0f, 0.0f);
    }
}
