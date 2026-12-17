#include "common.h"

/* matching device: VU0 box test and clip flag latency. */
static inline u32 outside_flags(const void *box, s128 point)
{
    /* matching device: keep the clip status in the return register. */
    register u32 flags asm("v0");
    __asm__ volatile(
        "qmtc2.ni %2,$vf4\n\t"
        "lqc2 $vf3,0(%1)\n\t"
        "lqc2 $vf5,16(%1)\n\t"
        "vsub.xyz $vf1,$vf4,$vf3\n\t"
        "vsub.w $vf2,$vf2,$vf2\n\t"
        "vabs.xyz $vf1,$vf1\n\t"
        "vsub.xyz $vf1,$vf1,$vf5\n\t"
        "vclipw.xyz $vf1,$vf2w\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
        "cfc2.ni %0,$vi18"
        : "=r"(flags) : "r"(box), "r"(point)
        : "vf1", "vf2", "vf3", "vf4", "vf5", "memory");
    return flags;
}

s32 func_00239EA8(void *box, s128 point)
{
    return (outside_flags(box, point) & 0x15) == 0;
}
