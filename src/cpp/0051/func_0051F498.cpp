#include "common.h"

struct Vec4 {
    u128 q;
    Vec4() {}
};

struct Matrix {
    Vec4 x, y, z, w;
    Matrix();
    Matrix &operator=(const Matrix &m) {
        x = m.x;
        y = m.y;
        z = m.z;
        w = m.w;
        return *this;
    }
};
struct Model { u8 pad[0x80]; Matrix world; };
extern "C" {
s32 func_0023C168(Model *, void *);
Matrix *func_0023CE90(Model *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

/* matching device: keep the matrix constructor and product in the caller. */
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

/* Layout inferred from the matrix and lookup parameters. */
struct Shape { u8 pad[0x30]; u8 key[0x24]; s32 index, flags; Matrix local; };
extern "C" void func_0035A1CC(Matrix *, Vec4 *, Matrix *);
extern "C" void func_0028572C(s32, u128, Matrix *, u128, s32, s32);

extern "C" void func_0051F498(Shape *self, Model *model, s32 a, s32 b, s32 mask, u8 skip)
{
    if (self->index < 0)
        self->index = func_0023C168(model, self->key);
    Matrix rot, m;
    if (self->index >= 0 && !skip) {
        Matrix &bone = func_0023CE90(model)[self->index];
        m = model->world * bone * self->local;
    } else {
        m = model->world * self->local;
    }
    Vec4 scale;
    func_0035A1CC(&rot, &scale, &m);
    func_0028572C(self->flags & mask, rot.w.q, &rot, scale.q, a, b);
}
