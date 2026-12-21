/* matching device: -mvu0-use-vf1-vf31 for the direction and transform matrices. */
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

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

struct Matrix {
    s128 row[4];
    Matrix();
    Matrix(s128, s128, s128, s128);
};

extern "C" {
void func_00248AF4(DbgDraw *, s32) throw();
void func_00248B10(DbgDraw *, s32) throw();
void func_00247C64(DbgDraw *, const Matrix *, s128, s32);
Matrix *func_00441F70(Matrix *, const void *, const Matrix *);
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
void func_004526F8(Matrix *, s128, s128, s128, s128);
void func_00248070(DbgDraw *, const Matrix *, s128, f32);
extern s8 D_0073B8E0, D_0073B8E8, D_0073B8F0;
extern s128 D_0073B900, D_0073B910, D_0073B920;
extern s8 D_0073B930, D_0073B938, D_0073B940;
extern s128 D_0073B950, D_0073B960, D_0073B970;
}

inline Matrix::Matrix(s128 x, s128 y, s128 z, s128 pos)
{
    func_004526F8(this, x, y, z, pos);
}

typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;
/* Keep the basis in packed words and the translation in VU lanes during the copy. */
struct Rows {
    Words x, y, z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

static inline Rows Translate(s128 t)
{
    Rows m;
    func_00441F40(&m);
    // The two masked moves write all four lanes.
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (Words)r1;
    m.z = r2;
    return Rows(m);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the floating-point Y bits above X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline Vec Normalize(Vec v)
{
    Vec len = __builtin_mips5900_vmul(15, v, v, v);
    len = __builtin_mips5900_vaddbc(11, len, len, 2, len);
    len = __builtin_mips5900_vaddbc(15, len, len, 4, len);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, len, 1));
    len = __builtin_mips5900_vmulf(15, v, inv, v);
    return len;
}

/* Inferred from the radial and vertical tests in func_00235BA0. */
struct Wave { f32 angle, value, radius, height, offset; u8 flag, active; };
extern "C" s32 func_00235BA0(const Wave *, s128, s128, s128, u8 *);

extern "C" s32 func_00235D04(const Wave *wave, s128 pos, s128 dir, s128 target, u8 draw, u8 mode)
{
    u8 inside;
    s32 result = func_00235BA0(wave, pos, dir, target, &inside);
    if (draw) {
        DbgDraw &d = GetD_0072C6E0();
        func_00248AF4(&d, mode);
        func_00248B10(&d, mode);

        Vec forward = Normalize((Vec)SetY(dir, 0.0f));
        s128 up = SetY(0, 1.0f);
        Vec offset = __builtin_mips5900_vmulf(15, (Vec)up, wave->offset, (Vec)up);
        Vec center = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        Vec right = Cross((Vec)up, forward);
        Matrix rotation(SetW((s128)right, 0.0f), up, SetW((s128)forward, 0.0f), (s128)unit);
        Matrix scale = Scale(Vec4(wave->radius, wave->height, wave->radius, 1.0f));

        if (!D_0073B8E0) {
            D_0073B900 = Vec4(0.0f, 1.0f, 0.0f, 0.4f);
            D_0073B8E0 = 1;
        }
        if (!D_0073B8E8) {
            D_0073B910 = Vec4(1.0f, 1.0f, 0.0f, 0.4f);
            D_0073B8E8 = 1;
        }
        if (!D_0073B8F0) {
            D_0073B920 = Vec4(1.0f, 0.0f, 0.0f, 0.4f);
            D_0073B8F0 = 1;
        }
        s128 color = *(result ? &D_0073B920 : (inside ? &D_0073B910 : &D_0073B900));
        Matrix transform = Translate((s128)center) * rotation * scale;
        func_00248070(&d, &transform, color, wave->angle);
    }
    return result;
}

/* Inferred from the radial and vertical tests in func_00236038. */
struct Bounds { f32 radius, height; u8 query; };
extern "C" s32 func_00236038(const Bounds *, s128, s128, s128, u8 *);

extern "C" s32 func_00236114(const Bounds *bounds, s128 pos, s128 dir, s128 target, u8 draw, u8 mode)
{
    u8 inside;
    s32 result = func_00236038(bounds, pos, dir, target, &inside);
    if (draw) {
        DbgDraw &d = GetD_0072C6E0();
        func_00248AF4(&d, mode);
        func_00248B10(&d, mode);

        Vec forward = Normalize((Vec)SetY(dir, 0.0f));
        s128 up = SetY(0, 1.0f);
        Vec right = Cross((Vec)up, forward);
        Matrix rotation(SetW((s128)right, 0.0f), up, SetW((s128)forward, 0.0f), (s128)unit);
        Matrix scale = Scale(Vec4(bounds->radius, bounds->height * 2.0f, bounds->radius, 1.0f));

        if (!D_0073B930) {
            D_0073B950 = Vec4(0.0f, 1.0f, 0.0f, 0.4f);
            D_0073B930 = 1;
        }
        if (!D_0073B938) {
            D_0073B960 = Vec4(1.0f, 1.0f, 0.0f, 0.4f);
            D_0073B938 = 1;
        }
        if (!D_0073B940) {
            D_0073B970 = Vec4(1.0f, 0.0f, 0.0f, 0.4f);
            D_0073B940 = 1;
        }
        s128 color = *(result ? &D_0073B970 : (inside ? &D_0073B960 : &D_0073B950));
        Matrix transform = Translate(pos) * rotation * scale;
        func_00247C64(&d, &transform, color, 0);
    }
    return result;
}
