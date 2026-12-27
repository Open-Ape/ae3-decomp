/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

struct Matrix {
    u128 r[4];
};

extern "C" {
void Matrix_construct(void *);
v4sf *Matrix_multiply(void *, const void *, const void *);
u128 simd_Vector_make(f32, f32, f32, f32);
}

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    /* matching device: copy the three scale rows and supply the last row from vf0. */
    ScaleMatrix(const ScaleMatrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = vz;
    }
};

static inline ScaleMatrix Scale(f32 k)
{
    ScaleMatrix m;
    Matrix_construct(&m);
    v4sf v = (v4sf)simd_Vector_make(k, k, k, 0.0f);
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    /* matching device: finish the temporary as well as its returned copy. */
    m.r[3] = vz;
    return result;
}

static inline Matrix operator*(const Matrix &a, const ScaleMatrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Layout inferred from the matrix and model accesses. */
struct Object {
    void *model;
    s32 index;
    bool visible, disabled;
};

extern "C" Matrix *Puppet_getLocalMatrices(void *);

/* Applies unit or zero scale to the bound punch node before drawing unless the visibility adjustment is disabled. */
extern "C" void enemy_Punch_preDraw(Object *self)
{
    if (self->model && !self->disabled) {
        Matrix *m = Puppet_getLocalMatrices(self->model);
        if (self->visible)
            m[self->index] = m[self->index] * Scale(1.0f);
        else
            m[self->index] = m[self->index] * Scale(0.0f);
    }
}
