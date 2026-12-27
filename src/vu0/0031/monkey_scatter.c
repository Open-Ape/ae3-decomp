/* matching device: enable VU0 for the cross product and rotation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;

/* matching device: vf0 supplies the unit numerator. */
register Vec unit asm("vf0");

extern u8 gameRandom[];
Vec randomDirectionInSpace(void);
f32 Random_float(void *, f32, f32);
void Matrix_construct(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_withW(s128, f32);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);

static inline Vec Normalize(Vec v)
{
    /* matching device: sum XYZ squares in vf3 while the axis stays in vf1. */
    register Vec sq asm("vf3") = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

s128 monkey_scatter(s128 dir, f32 angle)
{
    /* matching device: the two matrix calls and the row copies use slots 1, 3 and 2. */
    Matrix work[4];
    Vec r = randomDirectionInSpace();
    Vec v = (Vec)dir;
    /* matching device: keep the cross product in vf1. Only XYZ enter the length. */
    register Vec axis asm("vf1") = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(v, r), r, v);
    asm("" : "+j"(axis));
    Vec normal = Normalize(axis);
    f32 theta = Random_float(gameRandom, 0.0f, angle);
    Matrix_construct(&work[1]);
    theta *= 0.5f;
    normal = __builtin_mips5900_vmulf(15, normal, fastSin(theta), normal);
    s128 q = simd_withW((s128)normal, fastCos(theta));
    Matrix_construct(&work[3]);
    Matrix *m = Matrix_fromQuaternion(&work[3], (Vec)q);
    /* matching device: put the direction in vf3 before fetching the rows. */
    register Vec input asm("vf3") = v;
    Vec a = work[2].row[0] = m->row[0];
    Vec b = work[2].row[1] = m->row[1];
    Vec c = m->row[2];
    Vec t = __builtin_mips5900_vmulbc(15, a, input, 1, a);
    t = __builtin_mips5900_vmaddbc(15, t, b, input, 2, t);
    return (s128)__builtin_mips5900_vmaddbc(15, t, c, input, 4, t);
}
