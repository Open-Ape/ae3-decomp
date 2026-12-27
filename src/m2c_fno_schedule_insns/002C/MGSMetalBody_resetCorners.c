#include "common.h"

typedef int Words __attribute__((vector_size(16)));

/* matching device: pack scalar lanes directly in GPRs. The second pack uses
   only the low pair, so the upper lanes of this result are discarded. */
static inline Words Pair(f32 lo, f32 hi)
{
    Words pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(hi), "r"(lo));
    return pair;
}

/* The four positions and the trailing flag are inferred from their stores. */
typedef struct {
    u8 pad[0x40];
    Words corners[4];
    f32 values[4];
    u8 pad90[0x200];
    s32 field290;
} Region;

/* Puts the four imagined corners on which the robot's body rests in a flat rectangle and stops them; done once when
 * the robot is made. */
/* matching device: -fno-schedule-insns interleaves the packs and stores. */
void MGSMetalBody_resetCorners(Region *p)
{
    f32 zero = 0.0f;
    Words xp, zp, xn, zn;
    Words c3, c1, c2, c0;

    p->field290 = 0;
    xp = Pair(30.0f, zero);
    p->values[3] = zero;
    zp = Pair(60.0f, 1.0f);
    p->values[0] = zero;
    xn = Pair(-30.0f, zero);
    p->values[1] = zero;
    zn = Pair(-60.0f, 1.0f);
    p->values[2] = zero;
    /* matching device: keep both Z pairs live for the first corner. */
    __asm__("" : "+r"(zn) : "r"(zp));
    c3 = __builtin_mips5900_ppacw(zn, xn);
    c1 = __builtin_mips5900_ppacw(zp, xn);
    c2 = __builtin_mips5900_ppacw(zn, xp);
    c0 = __builtin_mips5900_ppacw(zp, xp);
    p->corners[3] = c3;
    p->corners[1] = c1;
    p->corners[2] = c2;
    p->corners[0] = c0;
}
