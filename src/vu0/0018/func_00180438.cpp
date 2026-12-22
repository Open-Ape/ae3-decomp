/* matching device: -mvu0-use-vf1-vf31 for the scale matrix. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous row (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
    Matrix();
};

/* Inferred from the fade counter, the bone index and the attachment sphere. */
struct Object {
    u8 pad[0x1CC];
    s16 frames;
    u8 pad1CE[2];
    void *model;
    s32 index;
    const u128 *sphere;
    bool active;
};

extern "C" {
u128 func_0044BD3C(f32, f32, f32, f32);
void func_00185C38(const Object *, Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00275FF8(void *);
Matrix *func_002764E4(void *);
}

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

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

static inline Matrix Inverse(const Matrix &m)
{
    Matrix temp;
    return *func_00359F44(&temp, &m);
}

/* Collapses the bone after thirty frames, otherwise poses it from the piece. */
extern "C" void func_00180438(Object *self)
{
    if (self->active) {
        if (self->frames >= 30) {
            u128 zero = (u128)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
            Matrix &bone = func_002764E4(self->model)[self->index];
            bone.row[0] = zero; bone.row[1] = zero; bone.row[2] = zero;
        } else {
            Matrix world;
            func_00185C38(self, &world);
            Matrix local = Scale(GetW(*self->sphere));
            local.row[3] = Point(*self->sphere);
            local = Inverse(local);
            Matrix inverse = Inverse(*func_00275FF8(self->model));
            world = inverse * world;
            func_002764E4(self->model)[self->index] = world * local;
        }
    }
}
