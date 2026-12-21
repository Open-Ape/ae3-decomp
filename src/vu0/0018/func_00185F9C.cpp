/* matching device: -mvu0-use-vf1-vf31 for plane projection and rotation. */
#include "m2c_ee_packed.h"

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

typedef float Vec __attribute__((vector_size(16)));

struct Matrix {
    s128 row[4];
    Matrix();
};

extern "C" {
void func_00248AF4(DbgDraw *, s32) throw();
void func_00248B10(DbgDraw *, s32) throw();
void func_00247C64(DbgDraw *, const Matrix *, s128, s32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

static inline Matrix Scale(s128 scale)
{
    Matrix m;
    /* matching device: vf0 supplies the homogeneous row. */
    register Vec unit asm("vf0");
    Vec s = (Vec)scale;
    m.row[0] = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.row[3] = (s128)unit;
    return Matrix(m);
}

static inline s128 SetW(s128 v, f32 w)
{
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(zw, v);
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

extern "C" {
f32 func_0049E974(s128);
s128 func_0044C3C8(s128, f32);
Matrix *func_00359E74(Matrix *, s128);
void func_00247D84(DbgDraw *, s128, s128, f32);
void func_00247A9C(DbgDraw *, s128, s128, s128, s128) throw();
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

extern "C" void func_00185F9C(const s128 *plane, const s128 *position, const s128 &color, u8 mode, f32 size)
{
    DbgDraw &d = GetD_0072C6E0();
    func_00248AF4(&d, mode);
    func_00248B10(&d, mode);

    // Project the point onto the plane using the plane offset in W.
    s128 normal = *plane;
    Vec point = (Vec)*position;
    f32 distance = Dot((Vec)normal, point) + func_0049E974(normal);
    Vec offset = __builtin_mips5900_vmulf(15, (Vec)normal, distance, (Vec)normal);
    Vec center = __builtin_mips5900_vsub(15, point, offset, point);

    Matrix m;
    /* matching device: form the Y axis using the zero and one lanes of vf0. */
    register Vec unit asm("vf0");
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    // Rotate the Y axis into the plane normal.
    Vec n = (Vec)*plane;
    Vec axis = Cross(up, n);
    f32 root = __builtin_sqrtf((Dot(up, n) + 1.0f) * 2.0f);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / root, axis);
    func_00359E74(&m, func_0044C3C8((s128)axis, root * 0.5f));
    m = m * Scale(Vec4(size, 0.0f, size, 1.0f));
    m.row[3] = SetW((s128)center, 1.0f);
    func_00247C64(&d, &m, color, 0);
    func_00247D84(&d, (s128)center, color, 1.0f);
    Vec line = __builtin_mips5900_vmulf(15, (Vec)*plane, size, (Vec)normal);
    line = __builtin_mips5900_vmulf(15, line, 0.5f, line);
    Vec end = __builtin_mips5900_vadd(15, center, line, center);
    func_00247A9C(&d, (s128)center, color, (s128)end, color);
}
