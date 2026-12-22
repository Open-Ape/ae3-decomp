/* Inverse of a 4x4 matrix by cofactors, without a determinant check. */
#include "common.h"

typedef f32 Vec __attribute__((vector_size(16)));

enum { X = 1, Y = 2, Z = 4, W = 8, XYZ = 7, XYZW = 15 };

/* VU0's constant register (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* matching device: these are macros, not inline functions, so that each vector stays in one variable. An inline
   function adds copies, which changes the register order. */
#define LOAD(v) __builtin_mips5900_vaddbc(XYZW, v, unit, X, v)
#define ZERO(v) v = __builtin_mips5900_vsub(XYZW, v, v, v)
#define ROTATE(v) v = __builtin_mips5900_vmr32(XYZW, v, v)
#define CROSS(a, b) __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a)
#define SCALE(v, row) v = __builtin_mips5900_vmul(XYZ, row, v, v)
#define DIVIDE(v) __builtin_mips5900_vmulf(XYZW, v, scale, v)

/* Adds (vmaddbc) or subtracts (vmsubbc) x + y + z of a product in one lane of the accumulator. */
#define SUM_LANE(op, lane, v) \
    acc = __builtin_mips5900_##op(lane, acc, one, v, X, acc); \
    acc = __builtin_mips5900_##op(lane, acc, one, v, Y, acc); \
    acc = __builtin_mips5900_##op(lane, acc, one, v, Z, acc)

/* The four signed 3x3 minors of the rows a, b, c, d for the column that is rotated out of xyz. */
#define COFACTORS(sum, even, odd) \
    p0 = CROSS(c, d); \
    p1 = __builtin_mips5900_vmove(XYZW, p0, p0); \
    p2 = CROSS(b, d); \
    SCALE(p0, b); \
    SCALE(p1, a); \
    p3 = CROSS(b, c); \
    SCALE(p2, a); \
    SCALE(p3, a); \
    acc = __builtin_mips5900_vmul(XYZW, one, sum, sum); \
    SUM_LANE(even, X, p0); \
    SUM_LANE(odd, Y, p1); \
    SUM_LANE(even, Z, p2); \
    SUM_LANE(odd, W, p3); \
    sum = __builtin_mips5900_vmaddbc(XYZW, acc, unit, unit, X, sum)

#define ROTATE_ROWS() \
    ROTATE(d); \
    ROTATE(c); \
    ROTATE(b); \
    ROTATE(a)

extern "C" Vec *func_00359F44(Vec *out, const Vec *in) {
    /* matching device: the place of the declarations of x, w, y and z sets their register order. */
    Vec x;
    Vec d = LOAD(in[3]);
    Vec w;
    Vec c = LOAD(in[2]);
    Vec y;
    Vec b = LOAD(in[1]);
    Vec z;
    ZERO(x);
    Vec a = LOAD(in[0]);
    Vec one = __builtin_mips5900_vaddbc(XYZW, x, unit, W, x);
    Vec p0, p1, p2, p3, acc;

    ZERO(w);
    COFACTORS(w, vmsubbc, vmaddbc);
    ROTATE_ROWS();
    COFACTORS(x, vmaddbc, vmsubbc);
    ROTATE_ROWS();
    ZERO(y);
    COFACTORS(y, vmsubbc, vmaddbc);
    ROTATE_ROWS();
    ZERO(z);
    COFACTORS(z, vmaddbc, vmsubbc);
    ROTATE(a);

    Vec det;
    det = __builtin_mips5900_vmulbc(X, x, a, X, det);
    det = __builtin_mips5900_vmaddbc(X, det, y, a, Y, det);
    det = __builtin_mips5900_vmaddbc(X, det, z, a, Z, det);
    det = __builtin_mips5900_vmaddbc(X, det, w, a, W, a);
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, W, det, X));

    Vec row3 = DIVIDE(w);
    Vec row0 = DIVIDE(x);
    Vec row1 = DIVIDE(y);
    Vec row2 = DIVIDE(z);
    out[0] = row0;
    out[1] = row1;
    out[2] = row2;
    out[3] = row3;
    return out;
}
