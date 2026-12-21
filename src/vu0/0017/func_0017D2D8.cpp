#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the scale matrices. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_002764AC(void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

static inline void SetRows(Matrix &m, u128 x, u128 y, u128 z, u128 pos)
{
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
}

static inline Matrix RotY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Pack(c, 0.0f, -s, 0.0f);
    u128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

static inline Matrix RotX(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

static inline Matrix RotZ(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Pack(c, s, 0.0f, 0.0f);
    u128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

/* matching device: vf0 supplies the homogeneous row. */
register Vec unit asm("vf0");

static inline void SetScale(Matrix &m, Vec v)
{
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)unit;
}

static inline Matrix ScaleVec(Vec v)
{
    Matrix m;
    SetScale(m, v);
    return Matrix(m);
}

static inline Matrix Scale(f32 k)
{
    Matrix m;
    Vec v = (Vec)func_0044BD3C(k, k, k, 0.0f);
    SetScale(m, v);
    return Matrix(m);
}

static inline Matrix Hidden()
{
    /* matching device: retain the zero across the matrix constructor. */
    register f32 z asm("s0") = 0.0f;
    Matrix m;
    Words pair;
    /* matching device: build the zero scale in integer registers. */
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(z));
    u128 p = (u128)__builtin_mips5900_ppacw(pair, pair);
    /* matching device: finish packing before distributing the vector to the row masks. */
    asm("" : "+r"(p));
    Vec v = (Vec)p;
    SetScale(m, v);
    return Matrix(m);
}

namespace {
/* Fields inferred from the joint initializer and the transform updates. */
struct Model { u8 pad[0x80]; Vec scale; };
struct Owner { u8 pad[4]; void *anchor; };
struct Link { u8 pad[0xC]; bool active; };
struct Joint {
    Model *model;
    s32 index, axis;
    bool visible;
    u8 padD[3];
    Matrix base, current;
    Owner *owner;
    bool reset;
    u8 pad95[3];
    f32 angle;
    u8 pad9C[0xC];
    f32 scale;
    u8 padAC[8];
    Link link;
};
}

extern "C" {
void func_00180248(Link *);
Matrix *func_002764E4(Model *);
Matrix *func_00275FF8(Model *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix func_0020CAB0(void *);
void func_00276500(Model *);
}

static inline Matrix Inverse(const Matrix &m)
{
    Matrix temp;
    return *func_00359F44(&temp, &m);
}

/* matching device: keep the destination in s3 so the three rotation paths share their tail. */
static inline Matrix *RotationTarget(Matrix *base, Joint *self)
{
    register Matrix *out asm("s3") = (Matrix *)(((u32)self->index << 6) + (u32)base);
    asm("" : "+r"(out));
    return out;
}

/* matching device: add the joint offset before the array address. */
static inline Matrix *AtIndex(s32 index, Matrix *matrices)
{
    return (Matrix *)(((u32)index << 6) + (u32)matrices);
}

extern "C" void func_0017D2D8(Joint *self)
{
    if (!self->model)
        return;
    Matrix *base = func_002764AC(self->model);
    if (self->owner) {
        bool changed = false;
        Link *link = &self->link;
        if (!self->link.active) {
            func_00180248(link);
            changed = true;
        }
        void *anchor = self->owner->anchor;
        if (anchor) {
            Matrix *world = func_002764E4(self->model);
            if (self->reset) {
                Matrix *dst = AtIndex(self->index, world);
                *dst = Hidden();
                self->current = *(Matrix *)((u32)world + ((u32)self->index << 6));
            } else {
                Matrix *dst = AtIndex(self->index, world);
                *dst = (Inverse(*func_00275FF8(self->model)) * func_0020CAB0(anchor)) *
                    ScaleVec(__builtin_mips5900_vmulf(15, self->model->scale, 1.75f, self->model->scale));
                self->current = *(Matrix *)((u32)world + ((u32)self->index << 6));
            }
            changed = true;
        }
        if (changed) {
            func_00276500(self->model);
            return;
        }
    } else {
        Matrix *world = func_002764E4(self->model);
        self->current = *AtIndex(self->index, world);
    }

    if (self->visible) {
        switch (self->axis) {
        case 0:
            *RotationTarget(base, self) = self->base * RotX(self->angle) * Scale(self->scale);
            break;
        case 1:
            *RotationTarget(base, self) = self->base * RotY(self->angle) * Scale(self->scale);
            break;
        case 2:
            *RotationTarget(base, self) = self->base * RotZ(self->angle) * Scale(self->scale);
            break;
        }
    } else {
        Matrix *dst = AtIndex(self->index, base);
        *dst = *dst * Scale(0.0f);
    }
}
