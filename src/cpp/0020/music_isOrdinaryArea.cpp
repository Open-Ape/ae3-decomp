#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

struct Name202 {
    v4si a;
    v4si b;
};

struct Obj202 {
    v4si name;
    v4si key;
};

extern "C" {
extern Name202 D_006DE050;
s32 simd_matchesPattern(v4si value, v4si key);
s32 music_isBossArea(Obj202 *self);
}

static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    /* matching device: check each byte against zero. */
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

static inline s32 MaskedEq(v4si value, v4si name)
{
    v4si eq;
    s32 r;
    value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)ZeroBytes(ZeroBytes(name)));
    /* matching device: compare the masked words. */
    __asm__("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(name));
    /* matching device: reduce the packed result to a single flag. */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

/* Whether an area is neither the travel station nor a boss area; only there the music becomes softer while the player
 * sneaks. */
extern "C" u8 music_isOrdinaryArea(Obj202 *self)
{
    Name202 n;
    v4si a = D_006DE050.a;
    /* matching device: hold the second half in a1. */
    register v4si b asm("$5") = D_006DE050.b;
    s32 found = 0;
    u8 r = 0;

    n.b = D_006DE050.b;
    n.a = a;
    if (MaskedEq(self->name, a)) {
        found = simd_matchesPattern(self->key, b) != 0;
    }
    if (!(u8)found) {
        r = music_isBossArea(self) == 0;
    }
    return r;
}
