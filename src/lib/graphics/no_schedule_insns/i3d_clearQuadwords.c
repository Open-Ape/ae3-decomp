#include "common.h"

/* matching device: the EE stores a zero quadword directly from $zero */
static inline void clear(u128 *p)
{
    __asm__ volatile("sq $0,%0" : "=m"(*p));
}

void i3d_clearQuadwords(u128 *p, u32 count)
{
    /* matching device: -fno-schedule-insns -fno-schedule-insns2 keep the scaled counts in t7 and a1. */
    register u32 n asm("t7") = (count & ~3U) << 4;
    register u32 k asm("a1") = count << 4;
    /* matching device: form both limits before the first branch, with the rounded one first. */
    asm(".set push\n\t.set noreorder\n\taddu %0,%2,%0\n\taddu %1,%2,%1\n\t.set pop"
        : "+r"(n), "+r"(k) : "r"(p));
    u128 *limit = (u128 *)n, *end = (u128 *)k;
    while (p != limit) {
        clear(&p[0]);
        clear(&p[1]);
        clear(&p[2]);
        clear(&p[3]);
        p += 4;
    }
    /* matching device: advance before storing to the preceding quadword. */
    if (p == end) return;
    ++p;
    asm("" : "+r"(p));
    clear(p - 1);
    if (p == end) return;
    ++p;
    clear(p - 1);
    if (p == end) return;
    ++p;
    asm("" : "+r"(p));
    clear(p - 1);
}
