// CharacterSelectModels_draw: places the two models at 0x40/0x44: translate(pos[i]) * rotation(Euler angles rot[i]), then
// refreshes them (Puppet_draw/E0), registers them (npcFace_setForMotion(i + 1, model, 3)) and calls shadow_addAt(m, 5,
// 0.4).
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
void Matrix_construct(Rows *);
void Matrix_multiply(void *, const void *, const void *);
Matrix *Matrix_fromQuaternion(Rows *, u128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(u128);
f32 simd_getY(u128);
f32 simd_getZ(u128);
u128 simd_withW(u128, f32);
u128 simd_multiplyQuaternions(u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    Matrix_construct(&m);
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
    Matrix_construct((Rows *)&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return simd_withW(Q(v), fastCos(half));
}

static inline u128 EulerQuat(u128 a)
{
    u128 qx = AxisQuat(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(a) * 0.5f);
    u128 qy = AxisQuat(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(a) * 0.5f);
    u128 qz = AxisQuat(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(a) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(qz, qy), qx);
}

static inline Matrix QuatMatrix(u128 q)
{
    Rows m;
    Matrix_construct(&m);
    return Matrix(*Matrix_fromQuaternion(&m, q));
}

struct Obj {
    u128 pos[2];
    u128 rot[2];
    void *model[2];
};

extern "C" {
void Puppet_preDraw(void *);
void Puppet_setMatrix(void *, Rows *);
void Puppet_draw(void *);
void Puppet_update(void *);
void npcFace_setForMotion(s32, void *, s32);
void shadow_addAt(Rows *, f32, f32);
void CharacterSelectModels_draw(Obj *self);
}

void CharacterSelectModels_draw(Obj *self)
{
    Rows m;
    Matrix_construct(&m);
    Puppet_preDraw(self->model[0]);
    m = Translate(self->pos[0]);
    m = m * QuatMatrix(EulerQuat(self->rot[0]));
    Puppet_setMatrix(self->model[0], &m);
    Puppet_draw(self->model[0]);
    Puppet_update(self->model[0]);
    npcFace_setForMotion(1, self->model[0], 3);
    shadow_addAt(&m, 5.0f, 0.4f);
    Puppet_preDraw(self->model[1]);
    m = Translate(self->pos[1]);
    m = m * QuatMatrix(EulerQuat(self->rot[1]));
    Puppet_setMatrix(self->model[1], &m);
    Puppet_draw(self->model[1]);
    Puppet_update(self->model[1]);
    npcFace_setForMotion(2, self->model[1], 3);
    shadow_addAt(&m, 5.0f, 0.4f);
}
