#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
extern Name wipe_area;
extern v4si wipe_areaOffset;
Name Octaword_fromText(const char *s) throw();
}

extern "C" void wipe_setAreaOffset(f32 x)
{
    f32 t = 1.0f - x;
    f32 t2 = t * t;
    t = t2 * t2;
    if (wipe_area == Octaword_fromText("zero") || wipe_area == Octaword_fromText("travel")) {
        wipe_areaOffset = Vec4(0.0f, t * 2.0f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("boss1")) {
        wipe_areaOffset = Vec4(0.0f, t * 1.8f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("boss2")) {
        wipe_areaOffset = Vec4(0.0f, t * -4.5f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("boss3")) {
        wipe_areaOffset = Vec4(0.0f, t * -4.5f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("boss4")) {
        wipe_areaOffset = Vec4(0.0f, t * 2.5f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("boss5")) {
        wipe_areaOffset = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("boss6")) {
        wipe_areaOffset = Vec4(0.0f, t * 4.0f, 0.0f, 0.0f);
    } else if (wipe_area == Octaword_fromText("specter1") || wipe_area == Octaword_fromText("specter1")) {
        wipe_areaOffset = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        wipe_areaOffset = Vec4(0.0f, t * -2.5f, 0.0f, 0.0f);
    }
}
