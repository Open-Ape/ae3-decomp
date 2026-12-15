#include "common.h"

typedef long long v2di __attribute__((vector_size(16)));

/* Lane i of v replaced by f: out-of-line copy of the game's element setter (getter is func_0044BD5C). */
u128 func_0044BD80(u128 v, s32 i, f32 f)
{
    /* matching device: register pins */
    register v2di mask asm("t7");
    register v2di bits asm("t6");
    s32 sh;

    i *= 4;
    /* matching device: move float bits before calculating the shift */
    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(f));
    __asm__ volatile ("" : "+r"(bits));
    sh = 16 - i;
    /* matching device: finish the lane shift before forming the mask */
    __asm__ volatile ("" : "+r"(sh), "+r"(bits));
    mask = (v2di)(u128)0xFFFFFFFF;
    bits = __builtin_mips5900_pand(bits, mask);
    /* matching device: rotate value and mask into lane i */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}
