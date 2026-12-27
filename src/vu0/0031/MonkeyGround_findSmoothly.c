/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline Words SetY(Words value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (Words)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline f32 GetY(Words v)
{
    Words rotated = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: extract the low word of the rotated vector. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

typedef union { Words words; Vec vector; } Position;
typedef struct { Position point; void *object; } Result;

Words MonkeyGround_find(Result *, Words);

/* Finds the ground for a moving monkey, but lets its height change by at most 0.6 units per call, so that steps look
 * smooth. */
Words MonkeyGround_findSmoothly(Result *self, Words point)
{
    MonkeyGround_find(self, point);
    f32 height = GetY((Words)Sub(self->point.vector, (Vec)point));
    if (height > 0.6f) {
        self->point.vector = Add((Vec)point, (Vec)SetY((Words)(u128)0, 0.6f));
    } else if (height < -0.6f) {
        self->point.vector = Sub((Vec)point, (Vec)SetY((Words)(u128)0, 0.6f));
    }
    return self->point.words;
}
