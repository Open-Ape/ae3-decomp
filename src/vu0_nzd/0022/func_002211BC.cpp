/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Model {
    u8 pad[0x30];
    u8 shown;
};

/* A turning model that blinks while its timer is short. Names are inferred. */
struct Item {
    Matrix transform;
    u8 pad40[0x10];
    s128 axis;
    Model *model;
    u8 pad64[4];
    f32 time;
    f32 angle;
};

extern "C" {
extern f32 D_00635484;
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_00267F8C(Model *, const Matrix *);
}

static inline s128 setW(s128 v, f32 w)
{
    /* matching device: insert the W lane using packed words. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline s128 axisTurn(s128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    Vec v = __builtin_mips5900_vmulf(15, (Vec)axis, s, (Vec)axis);
    return setW((s128)v, func_0036DBF4(half));
}

static inline Matrix turnMatrix(s128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline Matrix turn(s128 axis, f32 angle)
{
    Matrix m;
    m = turnMatrix(axisTurn(axis, angle * 0.5f));
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_002211BC(Item *self)
{
    if (self->model) {
        s32 frame = (s32)(self->time * D_00635484);
        bool shown = true;
        if (frame < 12)
            shown = frame % 3 != 0;
        self->model->shown = shown;
        Matrix m = self->transform * turn(self->axis, self->angle);
        func_00267F8C(self->model, &m);
    }
}
