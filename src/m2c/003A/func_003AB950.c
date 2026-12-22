#include "common.h"

/* four signed 1.15 fixed-point halfwords to floats, then v * scale + offset (hand-written VU0 block) */
u128 func_003AB950(u128 v, void *so) {
    __asm__ __volatile__(
        "pextlh $14, $0, %0\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x0(%1)\n"
        "psllw $14, $14, 16\n"
        "psraw $14, $14, 16\n"
        "qmtc2.ni $14, $vf4\n"
        "vitof15.xyzw $vf4, $vf4\n"
        "vaddax.xyzw ACC, $vf5, $vf0x\n"
        "vmadd.xyzw $vf4, $vf4, $vf6\n"
        "qmfc2.ni %0, $vf4"
        : "+r"(v) : "r"(so) : "$14", "memory");
    return v;
}
