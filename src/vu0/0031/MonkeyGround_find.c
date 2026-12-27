/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the vector instructions. */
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
    Words xy = Pair(x, y);
    Words zw = Pair(z, w);
    return (Words)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* Layout inferred from the two 48-byte trace records on the stack. */
typedef struct {
    Words point;
    u8 pad[24];
    s32 index;
    u8 hit;
} Trace;

void LineHit_construct(Trace *, Vec, Vec, s32, s32, s32);
void *getWallAttribute(s32);
extern s8 D_00741850, D_00741858, D_00741860, D_00741868;
extern Vec D_00741870, D_00741880, D_00741890, D_007418A0;
typedef struct { Words point; void *object; } Result;

/* Finds the ground near a point: first a little above to 35 units below it, then higher up; without ground the point
 * itself stays, with no surface. */
Words MonkeyGround_find(Result *out, Words point)
{
    Trace a, b;
    if (!D_00741850) {
        D_00741870 = (Vec)Pack(0, 4.5f, 0, 0);
        D_00741850 = 1;
    }
    if (!D_00741858) {
        D_00741880 = (Vec)Pack(0, -35.0f, 0, 0);
        D_00741858 = 1;
    }
    Vec v = (Vec)point;
    /* matching device: force the spill but allow the reload in a delay slot. */
    union { volatile Vec store; Vec load; } save = { (Vec)point };

    Vec end = Add(v, D_00741880);
    Vec start = Add(v, D_00741870);
    LineHit_construct(&a, start, end, 0, 0, 0);
    int hit = a.hit;
    /* matching device: schedule the hit test before the vector reload. */
    while (0) {}
    v = save.load;
    if (hit) {
        out->point = a.point;
        out->object = getWallAttribute(a.index);
    } else {
        if (!D_00741860) {
            D_00741890 = (Vec)Pack(0, 20.0f, 0, 0);
            D_00741860 = 1;
        }
        if (!D_00741868) {
            D_007418A0 = (Vec)Pack(0, -3.5f, 0, 0);
            D_00741868 = 1;
        }
        Vec retryStart = Add(v, D_00741890);
        Vec retryEnd = Add(v, D_007418A0);
        LineHit_construct(&b, retryStart, retryEnd, 0, 0, 0);
        if (b.hit) {
            out->point = b.point;
            out->object = getWallAttribute(b.index);
        } else {
            out->point = point;
            out->object = 0;
            return point;
        }
    }
    return out->point;
}
