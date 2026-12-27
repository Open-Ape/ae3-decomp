#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4sf row[4]; } Matrix;
/* matching device: bind the VU constant register */
register v4sf vf0 asm("vf0");

/* Writes the rotation matrix of a quaternion, without a shift. */
Matrix *Matrix_fromQuaternion(Matrix *out, v4sf q)
{
    /* matching device: bind the lane rotations and matrix intermediates to their retail registers. */
    v4sf *input;
    v4si y;
    int lanes;
    register v4sf b asm("vf3");
    v4si z;
    register v4si w asm("t7");
    register v4sf a asm("vf2");
    register v4sf c asm("vf4");
    v4sf one;
    v4sf accum;

    /* matching device: MMI quaternion permutations use a shared shift amount */
    __asm__ volatile(
        "nop\n\tnop\n\tnop\n\tmtsah $0,4\n\t"
        "qfsrv %0,%3,%3\n\t"
        "pexcw %1,%3\n\t"
        "qfsrv %1,%1,%1\n\t"
        "pexcw %1,%1\n\t"
        "qfsrv %2,%1,%1"
        : "=&r"(z), "=&r"(y), "=r"(w) : "r"(q));
    __asm__ volatile("" : "+r"(q)); /* matching device: retain q in its argument register. */
    lanes = 15;
    input = &q;
    q = __builtin_mips5900_vadd(lanes, q, q, *input);
    a = __builtin_mips5900_vsub(5, vf0, (v4sf) y, (v4sf) y);
    one = __builtin_mips5900_vaddbc(15, vf0, vf0, 8, vf0);
    b = __builtin_mips5900_vsub(6, vf0, (v4sf) z, (v4sf) z);
    accum = __builtin_mips5900_vmulbc(15, a, q, 2, a);
    accum = __builtin_mips5900_vmaddbc(1, accum, one, vf0, 8, accum);
    c = __builtin_mips5900_vsub(3, vf0, (v4sf) w, (v4sf) w);
    out->row[3] = vf0;
    out->row[0] = __builtin_mips5900_vmsubbc(15, accum, b, q, 4, one);
    accum = __builtin_mips5900_vmulbc(15, c, q, 4, accum);
    accum = __builtin_mips5900_vmaddbc(2, accum, one, vf0, 8, accum);
    out->row[1] = __builtin_mips5900_vmsubbc(15, accum, a, q, 1, a);
    accum = __builtin_mips5900_vmulbc(15, b, q, 1, accum);
    accum = __builtin_mips5900_vmaddbc(4, accum, one, vf0, 8, accum);
    out->row[2] = __builtin_mips5900_vmsubbc(15, accum, c, q, 2, q);
    return out;
}
