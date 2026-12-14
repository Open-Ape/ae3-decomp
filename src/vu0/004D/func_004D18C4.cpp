// func_004D18C4: places the two models at 0x40/0x44: translate(pos[i]) * rotation(Euler angles rot[i]), then
// refreshes them (func_002782D0/E0), registers them (func_00389540(i + 1, model, 3)) and calls func_00285E60(m, 5, 0.4).
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw(zw, xy));
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Rows &operator=(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
    Rows &operator=(const Matrix &m) { *(Matrix *)this = m; return *this; }
};

extern "C" {
void func_00441F40(Rows *);
void func_00441F70(void *, const void *, const void *);
Matrix *func_00359E74(Rows *, u128);
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0044C39C(u128);
f32 func_0044C3A8(u128);
f32 func_0044C3B8(u128);
u128 func_0044C3C8(u128, f32);
u128 func_0044C3DC(u128, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4sf)w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F40((Rows *)&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), func_0036DBF4(half));
}

static inline u128 EulerQuat(u128 a)
{
    u128 qx = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(a) * 0.5f);
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(a) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(a) * 0.5f);
    return func_0044C3DC(func_0044C3DC(qz, qy), qx);
}

static inline Matrix QuatMatrix(u128 q)
{
    Rows m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, q));
}

struct Obj {
    u128 pos[2];
    u128 rot[2];
    void *model[2];
};

extern "C" {
void func_00278014(void *);
void func_00275F78(void *, Rows *);
void func_002782D0(void *);
void func_002782E0(void *);
void func_00389540(s32, void *, s32);
void func_00285E60(Rows *, f32, f32);
void func_004D18C4(Obj *self);
}

void func_004D18C4(Obj *self)
{
    Rows m;
    func_00441F40(&m);
    func_00278014(self->model[0]);
    m = Translate(self->pos[0]);
    m = m * QuatMatrix(EulerQuat(self->rot[0]));
    func_00275F78(self->model[0], &m);
    func_002782D0(self->model[0]);
    func_002782E0(self->model[0]);
    func_00389540(1, self->model[0], 3);
    func_00285E60(&m, 5.0f, 0.4f);
    func_00278014(self->model[1]);
    m = Translate(self->pos[1]);
    m = m * QuatMatrix(EulerQuat(self->rot[1]));
    func_00275F78(self->model[1], &m);
    func_002782D0(self->model[1]);
    func_002782E0(self->model[1]);
    func_00389540(2, self->model[1], 3);
    func_00285E60(&m, 5.0f, 0.4f);
}
