/* matching device: enable VU0 for the cross product and rotation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;

/* matching device: vf0 supplies the unit numerator. */
register Vec unit asm("vf0");

extern u8 D_00698E48[];
Vec func_00359D08(void);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044C3C8(s128, f32);
Matrix *func_00359E74(Matrix *, Vec);

static inline Vec Normalize(Vec v)
{
    /* matching device: sum XYZ squares in vf3 while the axis stays in vf1. */
    register Vec sq asm("vf3") = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

s128 func_00317CEC(s128 dir, f32 angle)
{
    /* matching device: the two matrix calls and the row copies use slots 1, 3 and 2. */
    Matrix work[4];
    Vec r = func_00359D08();
    Vec v = (Vec)dir;
    /* matching device: keep the cross product in vf1. Only XYZ enter the length. */
    register Vec axis asm("vf1") = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(v, r), r, v);
    asm("" : "+j"(axis));
    Vec normal = Normalize(axis);
    f32 theta = func_0036F548(D_00698E48, 0.0f, angle);
    func_00441F40(&work[1]);
    theta *= 0.5f;
    normal = __builtin_mips5900_vmulf(15, normal, func_0036DA14(theta), normal);
    s128 q = func_0044C3C8((s128)normal, func_0036DBF4(theta));
    func_00441F40(&work[3]);
    Matrix *m = func_00359E74(&work[3], (Vec)q);
    /* matching device: put the direction in vf3 before fetching the rows. */
    register Vec input asm("vf3") = v;
    Vec a = work[2].row[0] = m->row[0];
    Vec b = work[2].row[1] = m->row[1];
    Vec c = m->row[2];
    Vec t = __builtin_mips5900_vmulbc(15, a, input, 1, a);
    t = __builtin_mips5900_vmaddbc(15, t, b, input, 2, t);
    return (s128)__builtin_mips5900_vmaddbc(15, t, c, input, 4, t);
}
