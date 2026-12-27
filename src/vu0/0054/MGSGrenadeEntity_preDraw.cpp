#include "game/entity/MGSGrenadeEntity.h"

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
s128 simd_Vector_make(f32, f32, f32, f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *matrix_setScaling(Matrix *, u128);
s32 Model_setMatrix(void *, Matrix *);
void collision_addSphere(s32, u128, f32, void *, s32);
void shadow_addBelow(u128, s32, f32, f32);
}

struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void Matrix_construct(Rows *);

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
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*matrix_setScaling(&m, (u128)simd_Vector_make(s, s, s, 0)));
}

extern "C" Matrix *Matrix_fromQuaternion(Matrix *, u128);

static inline Matrix Rotate(u128 direction)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, direction));
}

extern "C" void MGSGrenadeEntity_preDraw(MGSGrenadeEntity *self)
{
    self->position = self->current;
    Matrix result = Translate(self->current) * Rotate(self->rotation) * Scale(self->record->scale);
    Model_setMatrix(self->model, &result);
    shadow_addBelow(self->current, 0, self->record->shadowRadius, 80.0f);
}
