/* matching device: -mvu0-use-vf1-vf31 for the target vector addition. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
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
v4si func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_004585E0(Matrix *, u128);
s32 func_00267F8C(void *, Matrix *);
Matrix *func_00359EF8(Matrix *, u128, u128, u128);
Matrix *func_00359F44(Matrix *, const Matrix *);
}

/* matching device: construct the product in the return slot. */
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* matching device: copy the scale matrix from its local temporary. */
static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, (u128)func_0044BD3C(s, s, s, 0)));
}

/* matching device: keep the view matrix separate from the result. */
static inline Matrix Look(u128 eye, u128 target, u128 up)
{
    Matrix m;
    return Matrix(*func_00359EF8(&m, eye, target, up));
}

/* matching device: copy the inverse from a constructed matrix. */
static inline Matrix Inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*func_00359F44(&m, &a));
}

/* Layout inferred from the four point, scale and model accesses. */
struct Obj {
    u8 pad[0x30];
    u128 previous;
    u8 pad40[0x40];
    u128 pos;
    u8 pad90[0x10];
    u128 offset;
    u8 padB0[0x28];
    void *models[4];
    u128 points[4];
    f32 scales[4];
};

/* matching device: construct the product in the caller and keep the view local. */
static inline Matrix Build(u128 a, u128 b, u128 up, const f32 *scale)
{
    Matrix look = Look(a, b, up);
    return Inverse(look) * Scale(*scale);
}

extern "C" void func_004FA690(Obj *self)
{
    self->previous = self->pos;
    for (int i = 0; i < 4; ++i) {
        u128 eye = self->points[i];
        v4sf v = (v4sf)eye;
        u128 target = (u128)__builtin_mips5900_vadd(15, v, (v4sf)self->offset, v);
        /* matching device: keep the up vector in s1 across the matrix constructor. */
        register u128 up asm("s1") = (u128)func_0044BD3C(0, 1, 0, 0);
        asm("" : "+r"(up));
        Matrix result = Build(eye, target, up, &self->scales[i]);
        func_00267F8C(self->models[i], &result);
    }
}
