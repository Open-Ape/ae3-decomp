#include "common.h"

/* Nonzero if two 4x4 matrices are equal bit for bit. Written like its neighbours, the VU0 matrix routines: a C function
 * around one block of assembly. The compiler picks the registers and narrows the result to a byte. */
u8 I3dMatrix_isEqual(const void *a, const void *b)
{
    u8 same;
    s128 x, y;

    /* matching device: the comparison of whole registers, with the result cleared in the delay slot of each branch. */
    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t"
        "addiu %0,$0,1\n\t"
        "lq %1,0x00(%3)\n\tlq %2,0x00(%4)\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "pcpyud %1,%1,%1\n\tpcpyud %2,%2,%2\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "lq %1,0x10(%3)\n\tlq %2,0x10(%4)\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "pcpyud %1,%1,%1\n\tpcpyud %2,%2,%2\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "lq %1,0x20(%3)\n\tlq %2,0x20(%4)\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "pcpyud %1,%1,%1\n\tpcpyud %2,%2,%2\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "lq %1,0x30(%3)\n\tlq %2,0x30(%4)\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "pcpyud %1,%1,%1\n\tpcpyud %2,%2,%2\n\tbnel %1,%2,1f\n\taddiu %0,$0,0\n\t"
        "1:\n\t.set pop"
        : "=&r"(same), "=&r"(x), "=&r"(y) : "r"(a), "r"(b));
    return same;
}
