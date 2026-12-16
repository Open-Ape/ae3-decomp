#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 x, y, z; Vec pos; } Matrix;

Matrix *func_0047DAE4(Matrix *out, Vec pos)
{
    register Vec unit asm("vf0"); /* matching device: VU0 constant */
    /* matching device: assign distinct input and result vector registers. */
    register Vec src asm("vf2") = pos;

    register Vec p asm("vf1") = __builtin_mips5900_vmove(7, src, p);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    p = __builtin_mips5900_vmove(8, unit, p);
    out->y = y;
    out->x = m2c_ee_prot3w(y);
    out->z = m2c_ee_prot3w(out->x);
    out->pos = p;
    return out;
}
