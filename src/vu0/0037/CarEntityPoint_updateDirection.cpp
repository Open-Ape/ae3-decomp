// CarEntityPoint_updateDirection: turns an object by the analogue input (or eases its yaw toward a target angle), wraps the yaw,
// rebuilds its rotation matrix and stores the transformed point (1, 0, 0). Field names are inferred from their use
// here.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar pairs with EE ppacw. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 LowWord(u128 v)
{
    f32 f;
    /* matching device: the game's helper reads the low word with a sign-extending shift. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Vec4 { u128 q; };

struct Matrix;
extern "C" {
void Matrix_construct(Matrix *);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v2di);
u128 simd_withW(u128, f32);
u128 simd_multiplyQuaternions(u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
extern u128 D_006497C0;
}

struct Matrix {
    Vec4 r[4];
    Matrix() { Matrix_construct(this); }
};

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return simd_withW(Q(v), fastCos(half));
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si zw;
    /* matching device: pack w above the high half of v. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((v2di)zw, (v2di)v);
}

static inline u128 Euler(u128 a)
{
    u128 axis = simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f);
    f32 half = simd_getX((v2di)a) * 0.5f;
    v4si y = __builtin_mips5900_prot3w((v4si)a);
    v2di z = __builtin_mips5900_pcpyud((v2di)a, (v2di)(__int128_t)0);
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    u128 qx = SetW(Q(v), fastCos(half));
    u128 qy = AxisQuat(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), LowWord((u128)y) * 0.5f);
    u128 qz = AxisQuat(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), LowWord((u128)z) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(qz, qy), qx);
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return *Matrix_fromQuaternion(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline v4sf Transform(const Matrix &m, v4sf p)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, p);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, p);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, p);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, p);
}

static inline f32 reduce_period(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate with the FPU-only conversion pair. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline __attribute__((always_inline)) f32 wrap_angle(f32 angle)
{
    if (angle < 0.0f)
        return reduce_period(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce_period(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

struct Angle {
    f32 value;
    void add(f32 step) { value += step; }
    void wrap() { value = wrap_angle(value); }
};

struct Node {
    u8 pad[0x10];
    Matrix world;
    Matrix getWorld() const { return world; }
};

struct Obj {
    u8 pad[0x80];
    v4sf direction;
    Angle yaw;
    f32 target;
    u8 pad98[8];
    Matrix rotation;
    Node *node;
    u8 active;
};

extern "C" void CarEntityPoint_updateDirection(Obj *self)
{
    f32 input = 0.0f;
    if (self->active)
        input = -LowWord(D_006497C0);
    if (input > 0.5f)
        self->yaw.value += 0.01f;
    else if (input < -0.5f)
        self->yaw.value -= 0.01f;
    else
        self->yaw.add(wrap_angle(self->target - self->yaw.value) * 0.03333333f);
    self->yaw.wrap();
    self->rotation = Rotation(Euler((u128)MakeVec4(0.0f, self->yaw.value, 0.0f, 0.0f)));
    self->direction = Transform(self->node->getWorld() * self->rotation, (v4sf)(MakeVec4(1.0f, 0.0f, 0.0f, 1.0f)));
}
