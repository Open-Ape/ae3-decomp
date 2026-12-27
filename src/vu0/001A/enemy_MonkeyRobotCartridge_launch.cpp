/* matching device: -mvu0-use-vf1-vf31 for the constant vector vf0 and the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };

struct Matrix {
    s128 x, y, z, pos;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; pos = m.pos; }
    Matrix(const s128 *row) { x = row[0]; y = row[1]; z = row[2]; pos = row[3]; }
    Matrix(const Matrix &a, const Matrix &b);
    Matrix &operator=(const Matrix &m) { x = m.x; y = m.y; z = m.z; pos = m.pos; return *this; }
};

/* The same four rows while a translation is being built. */
struct Rows {
    Pair x, y, z;
    Vec pos;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; pos = m.pos; }
};

/* Layout inferred from the spin setup and the effect start. */
struct Debris {
    u8 body[0xA0];
    void *world;
    s32 effect;
    u8 padA8[4];
    f32 time;
};

extern "C" {
extern f32 game_pictureTime;
extern u8 gameRandom[];
extern const Name D_006D42C0;
void Matrix_construct(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
Vec randomDirectionInSpace();
f32 Random_float(void *, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_withW(s128, f32);
s128 *Matrix_fromQuaternion(Matrix *, s128);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void SoftTriangle_place(Debris *, const Matrix *);
void SoftTriangle_setSpin(Debris *, const Matrix &);
void SoftTriangle_addVelocity(Debris *, Vec);
s32 Scene_createModel(void *, const Name *, const Matrix *, s32);
}

static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline Vec squaredLength(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 inverseRoot(Vec d) { return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)); }

static inline Vec normalized(Vec v)
{
    Vec result = __builtin_mips5900_vmulf(15, v, inverseRoot(squaredLength(v)), v);
    return result;
}

/* Same result as normalized, but the unit vector replaces the squared length. */
static inline Vec unitVector(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, inverseRoot(d), d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec up()
{
    Vec v;
    /* matching device: the two masked writes define all four lanes before use. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Pair packW(Vec v, f32 w)
{
    Words zw;
    /* matching device: insert W next to the unchanged Z lane. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return __builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Vec withW(Vec v, f32 w)
{
    Pair packed = packW(v, w);
    return (Vec)packed;
}

static inline Matrix Scale(f32 x, f32 y, f32 z)
{
    Matrix m;
    Matrix_construct(&m);
    s128 size = simd_Vector_make(x, y, z, 0.0f);
    Vec s = (Vec)size;
    m.x = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.pos = (s128)unit;
    return Matrix(m);
}

static inline Matrix Rotation(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return Matrix(Matrix_fromQuaternion(&m, q));
}

static inline s128 AxisQuat(Vec axis, f32 half)
{
    Vec part = scale(axis, fastSin(half));
    /* matching device: keep the scaled axis in its own vector register before it is saved across the call. */
    asm("" : "+j"(part));
    s128 v = (s128)part;
    return simd_withW(v, fastCos(half));
}

static inline Matrix AxisAngle(Vec axis, f32 angle)
{
    f32 half = angle * 0.5f;
    Matrix m;
    Matrix_construct(&m);
    m = Rotation(AxisQuat(axis, half));
    return Matrix(m);
}

static inline Rows Translation(Vec t)
{
    Rows m;
    Matrix_construct(&m);
    Vec w;
    /* The two masked moves write all four lanes. */
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.pos = w;
    m.x = (Pair)r0;
    m.y = r1;
    m.z = (Pair)r2;
    return Rows(m);
}

static inline void Place(Matrix &dst, const Rows &m)
{
    dst.x = (s128)m.x;
    dst.y = (s128)m.y;
    dst.z = (s128)m.z;
    dst.pos = (s128)m.pos;
}

inline Matrix::Matrix(const Matrix &a, const Matrix &b)
{
    Matrix_construct(this);
    Matrix_multiply(this, &a, &b);
}

/* Throws a piece from a point: random turn, spin about the side axis, speed and the attached effect. */
extern "C" void enemy_MonkeyRobotCartridge_launch(Debris *self, void *world, const Vec *origin, const Vec *velocity)
{
    self->world = world;
    f32 one = 1.0f;
    Matrix pose(Scale(one, one, one),
        AxisAngle(withW(normalized(randomDirectionInSpace()), one), Random_float(gameRandom, -3.1415927f, 3.1415927f)));
    Pair at = packW(*origin, one);
    pose.pos = (s128)at;
    SoftTriangle_place(self, &pose);
    Vec side = unitVector(cross(*velocity, up()));
    SoftTriangle_setSpin(self, AxisAngle(side, game_pictureTime * -50.265484f));
    SoftTriangle_addVelocity(self, scale(*velocity, game_pictureTime));
    Name name;
    Place(pose, Translation(*origin));
    name = D_006D42C0;
    self->effect = Scene_createModel(world, &name, &pose, 0);
    self->time = 5.0f;
}
