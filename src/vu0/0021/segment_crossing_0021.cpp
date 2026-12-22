#include "common.h"

struct Lane;
struct Vec4 {
    u128 q;
    Lane operator[](s32 i);
};
struct Matrix {
    Vec4 row[4];
    Matrix();
    Vec4 &operator[](s32 i) { return row[i]; }
};
struct Area;

extern "C" {
u128 func_0044BD80(u128, s32, f32);
s32 func_0021C840(Area *, Vec4 *, Vec4, Vec4, Vec4, Vec4, s32);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 t;
        /* matching device: the lane is shifted down with the quadword funnel shift after the padding nops. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
    void operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
};
inline Lane Vec4::operator[](s32 i) { return Lane(this, i); }

/* True when a line parameter lies outside the segment. */
static inline bool OutsideUnit(Vec4 &v, s32 i)
{
    if (v[i] < 0.0f || v[i] > 1.0f) return true;
    return false;
}

/* Crosses segment a-b with segment c-d in one of the three axis planes (0: xy, 1: xz, 2: yz).
   Returns 1 and writes the two plane lanes of hit when they meet. */
extern "C" s32 func_0021C840(Area *, Vec4 *hit, Vec4 a, Vec4 b, Vec4 c, Vec4 d, s32 plane)
{
    Matrix m, inv;
    f32 ax, ay, bx, by, cx, cy, dx, dy;
    switch (plane) {
    case 0:
        ax = a[0]; ay = a[1];
        bx = b[0]; by = b[1];
        cx = c[0]; cy = c[1];
        dx = d[0]; dy = d[1];
        break;
    case 1:
    default:
        ax = a[0]; ay = a[2];
        bx = b[0]; by = b[2];
        cx = c[0]; cy = c[2];
        dx = d[0]; dy = d[2];
        break;
    case 2:
        ax = a[1]; ay = a[2];
        bx = b[1]; by = b[2];
        cx = c[1]; cy = c[2];
        dx = d[1]; dy = d[2];
        break;
    }

    Vec4 rhs, t;
    s32 result = 0;
    f32 ux = bx - ax;
    f32 uy = by - ay;
    m[0][0] = ux;
    m[0][1] = cx - dx;
    m[1][0] = uy;
    m[1][1] = cy - dy;
    rhs[0] = cx - ax;
    rhs[1] = cy - ay;

    f32 det = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    if (det == 0.0f) return 0;
    inv[0][0] = m[1][1] / det;
    /* matching device: the result is set here, so its 1 is also the lane index of the statements below. */
    result = 1;
    inv[0][1] = -m[0][1] / det;
    inv[1][0] = -m[1][0] / det;
    inv[1][1] = m[0][0] / det;

    t[0] = inv[0][0] * rhs[0] + inv[0][1] * rhs[1];
    t[1] = inv[1][0] * rhs[0] + inv[1][1] * rhs[1];
    if (OutsideUnit(t, 0)) return 0;
    if (OutsideUnit(t, 1)) return 0;

    switch (plane) {
    case 0:
        (*hit)[0] = ax + t[0] * ux;
        (*hit)[1] = ay + t[0] * uy;
        break;
    case 1:
    default:
        (*hit)[0] = ax + t[0] * ux;
        (*hit)[2] = ay + t[0] * uy;
        break;
    case 2:
        (*hit)[1] = ax + t[0] * ux;
        (*hit)[2] = ay + t[0] * uy;
        break;
    }
    return result;
}
