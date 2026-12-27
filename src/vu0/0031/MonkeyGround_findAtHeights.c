/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the vector instructions. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair64 __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline Words Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (Words)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* Replaces the Y lane of a vector. */
static inline Words WithY(Words v, Words from)
{
    Words y = __builtin_mips5900_prot3w(from);
    Pair64 high = __builtin_mips5900_pcpyud((Pair64)v, (Pair64)v);
    s32 bits;
    Words low;
    /* matching device: select the low word after the rotation. */
    __asm__("sll %0,%1,0" : "=r"(bits) : "r"(y));
    /* matching device: combine the new height and the original X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(bits), "r"(v));
    return (Words)__builtin_mips5900_pcpyld(high, (Pair64)low);
}

/* Layout inferred from the two 48-byte trace records on the stack. */
typedef struct {
    Words point;
    u8 pad[24];
    s32 index;
    u8 hit;
} Trace;

/* matching device: the last argument is a byte flag here, as in MonkeyGround_findFarBelow. */
void LineHit_construct(Trace *, Vec, Vec, s32, s32, u8);
void *getWallAttribute(s32);
extern s8 D_007418B0, D_007418B8;
extern Vec D_007418C0, D_007418D0;
typedef struct { Words point; void *object; } Result;

/* Traces down through a point; without a hit it tries once more at the height of the second point. */
Words MonkeyGround_findAtHeights(Result *out, Words point, Words other)
{
    Trace first, second;
    if (!D_007418B0) {
        D_007418C0 = (Vec)Pack(0, 20.0f, 0, 0);
        D_007418B0 = 1;
    }
    if (!D_007418B8) {
        D_007418D0 = (Vec)Pack(0, -40.0f, 0, 0);
        D_007418B8 = 1;
    }

    Vec end = Add((Vec)point, D_007418D0);
    Vec start = Add((Vec)point, D_007418C0);
    LineHit_construct(&first, start, end, 0, 0, 0);
    if (first.hit) {
        out->point = first.point;
        out->object = getWallAttribute(first.index);
        return out->point;
    }

    Words retry = WithY(point, other);
    Vec retryStart = Add((Vec)retry, D_007418C0);
    Vec retryEnd = Add((Vec)retry, D_007418D0);
    LineHit_construct(&second, retryStart, retryEnd, 0, 0, 0);
    if (second.hit) {
        out->point = second.point;
        out->object = getWallAttribute(second.index);
        return out->point;
    }
    out->point = retry;
    out->object = 0;
    return retry;
}
