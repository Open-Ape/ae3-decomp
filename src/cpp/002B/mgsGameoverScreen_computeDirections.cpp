#include "common.h"

/* Layout inferred from the four halfword loads and two float stores per segment. */
typedef struct {
    s16 x0, y0, x1, y1;
} Segment;

typedef struct {
    f32 x, y;
} Direction;

extern Segment D_00693222[120];
extern Direction D_006935E8[120];

/* matching device: keep the two issue gaps before the EE reciprocal square root. */
static inline f32 RSqrt(f32 n, f32 v)
{
    f32 r;
    __asm__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "0"(n), "f"(v));
    return r;
}

/* Calculates the direction of every line of the game over picture, along which the lines fly in. */
extern "C" void mgsGameoverScreen_computeDirections(void)
{
    Segment *s = D_00693222;
    Direction *d = D_006935E8;
    s32 i;

    for (i = 0; i < 120; i++) {
        s32 x0 = s->x0, x1 = s->x1, y0 = s->y0, y1 = s->y1;
        f32 dx = x0 - x1;
        f32 dy = y0 - y1;
        ++s;
        f32 lengthSquared = dx * dx + dy * dy;
        dx = -dx;
        /* matching device: retain the reciprocal length in f0 across both products. */
        register f32 r asm("$f0") = RSqrt(1.0f, lengthSquared);
        dy = -dy;
        d->x = dx * r;
        d->y = dy * r;
        ++d;
    }
}
