#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Projects a point with a matrix and converts the result to integers with four binary places, as the graphics chip
 * takes them; gives debug texts their depth. */
void debugDraw_projectToFixedPoint(v4sf *out, const v4sf *rows, const v4sf *point)
{
    v4sf m[4], p = *point, t, o;
    m[0] = rows[0];
    m[1] = rows[1];
    m[2] = rows[2];
    m[3] = rows[3];
    t = __builtin_mips5900_vmulbc(15, m[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m[3], p, 8, o);
    *out = o;

    /* matching device: project and convert the transformed coordinates in vf1 */
    __asm__ volatile("lqc2 $vf1,0(%0)\n\tvaddx.xyzw $vf1,$vf1,$vf0x\n\t"
                     "vdiv Q,$vf0w,$vf1w\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\t"
                     "vftoi4.xyz $vf1,$vf1\n\tvftoi0.w $vf1,$vf1\n\tsqc2 $vf1,0(%0)"
                     : : "r"(out) : "memory", "vf1");
}
