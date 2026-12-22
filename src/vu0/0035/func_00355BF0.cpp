/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// func_00355BF0: updates the camera matrix at +0x270. A pending source matrix is copied and the followed position is
// restarted from it. Otherwise the matrix is built from the followed position, the view direction, the shake angles,
// the scale and the pivot. Field names are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant basis vector. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
void func_0044D264(Matrix *, u128, u128, u128, u128);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
    Matrix(u128 a, u128 b, u128 c, u128 d) { func_0044D264(this, a, b, c, d); }
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() { func_00441F40((Matrix *)this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* A followed position. Its height is kept apart at +0x4C. Layout shared with the shift at +0x1F0. */
struct Follow {
    f32 f0, f4;
    u8 pad8[8];
    u128 v10, v20, v30;
    f32 f40, f44;
    u8 pad48[4];
    f32 f4C, f50, f54;
    u8 pad58[8];
    void set(u128 v);
};

struct Camera {
    Follow target;
    u8 pad60[0x10];
    u128 v70;
    u8 pad80[0x2C];
    f32 height;
    u8 padB0[0x10];
    u128 vC0;
    u128 forward;
    u8 padE0[0x64];
    f32 yaw;
    u8 pad148[0x18];
    f32 pitch;
    u8 pad164[0x18];
    f32 roll;
    u8 pad180[0x20];
    u128 scale;
    u8 pad1B0[0x2C];
    f32 scaleY;
    u8 pad1E0[0x10];
    Follow shift;
    u128 pivot;
    u128 origin;
    Matrix matrix;
    Matrix *source;
};

extern "C" {
void func_003555C4(Camera *);
void func_00355934(void *, u128);
void func_00355794(void *);
f32 func_0044C3A8(u128);
u128 func_0047DACC(u128, f32);
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044C3C8(u128, f32);
u128 func_0044C3DC(u128, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00359E74(Matrix *, u128);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00355BF0(Camera *self, u128 offset);
}

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(u128 v) { return GetX(Q(__builtin_mips5900_prot3w((v4si)v))); }
static inline f32 GetZ(u128 v) { return GetX((u128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0)); }

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    /* matching device: replace the second lane without a memory spill. */
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

inline void Follow::set(u128 v)
{
    f32 zero = 0.0f;
    f4 = zero;
    f0 = zero;
    u128 flat = SetY(v, zero);
    v10 = flat;
    v30 = flat;
    v20 = flat;
    f32 y = func_0044C3A8(v);
    f4C = y;
    f54 = y;
    f50 = y;
    f44 = zero;
    f40 = zero;
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    /* matching device: interleave the new W with the original Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

static inline u128 Add(u128 a, u128 b)
{
    v4sf t = F(a);
    return Q(__builtin_mips5900_vadd(15, t, F(b), t));
}

static inline u128 Cross(u128 a, u128 b)
{
    v4sf t = F(b);
    return Q(__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(F(a), t), t, F(a)));
}

static inline u128 AxisY()
{
    v4sf p;
    p = __builtin_mips5900_vsub(13, vz, vz, p);
    p = __builtin_mips5900_vaddbc(2, vz, vz, 8, p);
    return Q(p);
}

static inline u128 AxisAngle(u128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = func_0036DA14(half);
    v4sf xyz = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline u128 Euler(u128 angle)
{
    u128 x = AxisAngle(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), GetX(angle));
    u128 y = AxisAngle(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(angle));
    u128 z = AxisAngle(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), GetZ(angle));
    return func_0044C3DC(func_0044C3DC(z, y), x);
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline Rows Translation(u128 t)
{
    Rows m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(u128)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (v2di)r0;
    m.y = r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix Scaling(u128 v)
{
    Matrix m;
    v4sf a = F(v), b = F(v), c = F(v);
    m.x = Q(__builtin_mips5900_vsub(14, a, a, a));
    m.y = Q(__builtin_mips5900_vsub(13, b, b, b));
    m.z = Q(__builtin_mips5900_vsub(11, c, c, c));
    m.w = Q(vz);
    return Matrix(m);
}

template <class A, class B>
static inline Matrix operator*(const A &a, const B &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
}

void func_00355BF0(Camera *self, u128 offset)
{
    Matrix *source = self->source;
    if (source) {
        self->matrix = *source;
        func_003555C4(self);
        self->target.set(source->w);
        f32 zero = 0.0f;
        self->shift.f4 = zero;
        self->shift.f0 = zero;
        self->shift.v10 = 0;
        self->shift.v30 = 0;
        self->shift.v20 = 0;
        self->shift.f4C = zero;
        self->shift.f54 = zero;
        self->shift.f50 = zero;
        self->shift.f44 = zero;
        self->shift.f40 = zero;
        func_00355934(&self->forward, source->z);
        self->source = 0;
        return;
    }
    func_00355794(&self->forward);
    f32 height = self->height;
    u128 eye = SetY(self->target.v10, self->target.f4C);
    eye = Add(Add(Add(eye, func_0047DACC(self->v70, height)), self->vC0), offset);
    eye = SetW(eye, 1.0f);
    u128 up = AxisY();
    u128 forward = self->forward;
    Matrix basis(Cross(up, forward), up, forward, Q(vz));
    u128 angles = func_0044BD3C(self->pitch, self->yaw, self->roll, 0.0f);
    self->matrix = Translation(Add(Add(eye, SetY(0, GetY(self->pivot))), self->origin)) * basis * Rotation(Euler(angles)) *
                 Scaling(SetY(self->scale, self->scaleY)) *
                 Translation(Q(__builtin_mips5900_vsub(15, __builtin_mips5900_vsub(15, vz, vz, vz), F(self->pivot), vz)));
}
