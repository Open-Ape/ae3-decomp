#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair directly from the floating-point bit patterns. */
static __inline__ __attribute__((always_inline)) s128 pack(float x, float y, float z, float w)
{
    s128 xy, zw;
    /* matching device: combine x and y with a single ppacw. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: combine z and w with a single ppacw. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

extern s8 D_007359D0;
extern s128 D_007359E0[8];

/* Returns eight shared corners that probably describe a fixed suction volume extending from minus five to sixty units
 * along the trunk axis. */
s128 *ElephantSuctionVolume_getFixedCorners(void)
{
    if (!D_007359D0) {
        D_007359E0[0] = pack(-10, -10, -5, 0);
        D_007359E0[1] = pack(10, -10, -5, 0);
        D_007359E0[2] = pack(-10, 10, -5, 0);
        D_007359E0[3] = pack(10, 10, -5, 0);
        D_007359E0[4] = pack(-40, -40, 60, 0);
        D_007359E0[5] = pack(40, -40, 60, 0);
        D_007359E0[6] = pack(-40, 40, 60, 0);
        D_007359E0[7] = pack(40, 40, 60, 0);
        /* matching device: write the guard after initializing the array. */
        *(volatile s8 *)&D_007359D0 = 1;
    }
    return D_007359E0;
}
