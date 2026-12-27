#include "common.h"

typedef struct { u128 row[3]; u128 translation; } Matrix;

/* matching device: fixed-register VU0 quaternion expansion with partial ACC updates */
static inline void rotation(Matrix *m, const u128 *q)
{
    __asm__ volatile(
        "lqc2 $vf4,0(%1)\n\t"
        "vaddw.xyz $vf1,$vf0,$vf0w\n\t"
        "vadd.xyz $vf5,$vf4,$vf4\n\t"
        "vmulx.xyz $vf6,$vf5,$vf4x\n\t"
        "vmuly.yz $vf7,$vf5,$vf4y\n\t"
        "vmulz.z $vf8,$vf5,$vf4z\n\t"
        "vmulw.xyz $vf9,$vf5,$vf4w\n\t"
        "vaddaw.x ACC,$vf0,$vf0w\n\t"
        "vmsubaz.x ACC,$vf1,$vf8z\n\t"
        "vmsuby.x $vf10,$vf1,$vf7y\n\t"
        "vaddz.y $vf10,$vf6,$vf9z\n\t"
        "vsuby.z $vf10,$vf6,$vf9y\n\t"
        "vsubw.w $vf10,$vf0,$vf0w\n\t"
        "vmsubx.x $vf11,$vf1,$vf6x\n\t"
        "vaddx.y $vf11,$vf0,$vf11x\n\t"
        "vadday.x ACC,$vf0,$vf6y\n\t"
        "vmsubz.x $vf11,$vf1,$vf9z\n\t"
        "vaddx.z $vf11,$vf7,$vf9x\n\t"
        "vsubw.w $vf11,$vf0,$vf0w\n\t"
        "vaddaz.x ACC,$vf0,$vf6z\n\t"
        "vmaddy.x $vf12,$vf1,$vf9y\n\t"
        "vaddaz.y ACC,$vf0,$vf7z\n\t"
        "vmsubx.y $vf12,$vf1,$vf9x\n\t"
        "vaddaw.z ACC,$vf0,$vf0w\n\t"
        "vmsubax.z ACC,$vf1,$vf6x\n\t"
        "vmsuby.z $vf12,$vf1,$vf7y\n\t"
        "vsubw.w $vf12,$vf0,$vf0w\n\t"
        "sqc2 $vf10,0(%0)\n\t"
        "sqc2 $vf11,16(%0)\n\t"
        "sqc2 $vf12,32(%0)"
        : : "r"(m), "r"(q) : "memory");
}

/* Builds a matrix from a rotation and a position; the first step from a posture of a motion to the matrix of a node. */
void I3dMatrix_fromQuaternionAndPosition(Matrix *m, const u128 *q, const u128 *pos)
{
    rotation(m, q);
    m->translation = *pos;
}
