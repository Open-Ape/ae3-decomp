#include "game/entity/GrenadeEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_004585E0(Matrix *, u128);
s32 func_00267F8C(void *, Matrix *);
void func_00285774(s32, u128, f32, void *, s32);
void func_00285EEC(u128, s32, f32, f32);
}

struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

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
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, (u128)func_0044BD3C(s, s, s, 0)));
}

extern "C" Matrix *func_00359E74(Matrix *, u128);

static inline Matrix Rotate(u128 direction)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, direction));
}

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void GrenadeEntity_preDraw(GrenadeEntity *self)
{
    (u128 &)self->position = (u128)self->location;
    func_00285774(4, (u128)self->location, self->params->shapeRadius, self, 0);
    Matrix result = Translate((u128)self->location) * Rotate((u128)self->rotation) * Scale(self->params->scale);
    func_00267F8C(self->model, &result);
    func_00285EEC((u128)self->location, 0, self->params->range, 80.0f);
}
