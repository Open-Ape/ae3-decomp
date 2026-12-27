/* matching device: use the VU0 builtins and limit the scheduler queue to two entries. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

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

typedef struct {
    Words point;
    Words detail;
    s32 field20, field24;
    s32 index;
    u8 hit;
} Trace;

void LineHit_construct(Trace *, Words, Words, s32, s32, u8);
void *getWallAttribute(s32);
extern s8 D_007418E0, D_007418E8;
extern Vec D_007418F0, D_00741900;

typedef struct { Words point; void *object; } Result;

/* Finds the ground up to 200 units below a monkey that falls; without ground the point itself stays, with no surface. */
Words MonkeyGround_findFarBelow(Result *out, Words point)
{
    Trace trace;
    if (!D_007418E0) {
        D_007418F0 = (Vec)Pack(0, 15, 0, 0);
        D_007418E0 = 1;
    }
    if (!D_007418E8) {
        D_00741900 = (Vec)Pack(0, -200, 0, 0);
        D_007418E8 = 1;
    }
    Words start = (Words)Add((Vec)point, D_007418F0);
    Words end = (Words)Add((Vec)point, D_00741900);
    LineHit_construct(&trace, start, end, 0, 0, 0);
    if (trace.hit) {
        Words hitPoint = trace.point;
        /* matching device: load the hit position before the object index. */
        __asm__("" : "+r"(hitPoint));
        out->point = hitPoint;
        out->object = getWallAttribute(trace.index);
    } else {
        out->point = point;
        out->object = 0;
    }
    return out->point;
}
