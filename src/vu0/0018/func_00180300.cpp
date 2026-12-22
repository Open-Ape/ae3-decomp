/* matching device: -mvu0-use-vf1-vf31 for the scale matrices. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous row (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" u128 func_0044BD3C(f32, f32, f32, f32);

static inline Matrix Scale(f32 k)
{
    Matrix m;
    Vec v = (Vec)func_0044BD3C(k, k, k, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

/* matching device: replace the W lane with one while preserving XYZ. */
static inline u128 Point(u128 v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

static inline f32 GetW(s128 v)
{
    f32 result;
    /* matching device: read the rotated low word. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(m2c_ee_prot3w(m2c_ee_pcpyud(v, (s128)0))));
    return result;
}

/* Inferred from the point transform update. */
struct Object {
    u8 pad[0x1D0];
    void *model;
    s32 index;
    u128 *sphere;
    bool active;
};

extern "C" {
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00275FF8(void *);
Matrix *func_002764E4(void *);
void func_0018503C(Object *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

extern "C" void func_00180300(Object *self)
{
    if (self->model) {
        Matrix local = Scale(GetW(*self->sphere));
        local.row[3] = Point(*self->sphere);
        Matrix *base = func_00275FF8(self->model);
        Matrix *bones = func_002764E4(self->model);
        Matrix world = *base * bones[self->index] * local;
        func_0018503C(self, &world);
        self->active = true;
    }
}
