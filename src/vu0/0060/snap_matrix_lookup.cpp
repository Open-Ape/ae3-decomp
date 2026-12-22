/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
/* matching device: a second name type gives the fallback lookup its own stack slot. */
struct Key { s128 lo, hi; };
struct Matrix {
    s128 x, y, z, w;
};

/* Layout inferred from the matrix copies and the model and child calls. Names are guesses. */
struct Actor {
    u8 pad[0x64C];
    void *model;
    u8 pad650[0x10];
    u8 pose[0x10];
    s128 rotation;
    u8 pad680[0xA0];
    Matrix dragged;
    u8 pad760[0xC0];
    Matrix base;
    u8 pad860[0x64];
    void *child;
};

extern "C" {
extern const s128 D_0071B830, D_0071B840, D_0071B850, D_0071B860, D_0071B870, D_0071B880;
extern const s128 D_0071B890, D_0071B8C0, D_0071B8F0, D_0071B940;
extern const Name D_0071B8A0, D_0071B8D0, D_0071B900, D_0071B920;
extern const Key D_0071B950;
void func_00441F40(Matrix *);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
Matrix *func_0037A1CC(void *);
void *func_00268AA4(void *);
s32 func_00256444(void *, const Name &);
s32 func_00256490(void *, s32, Matrix *);
s32 func_00382F0C(void *, Matrix *);
}

static inline Matrix rotation(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, q);
}

static inline void translate(Matrix &copy, Matrix &m, s128 position)
{
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    copy = m;
}

static inline void multiply(Matrix &result, const Matrix &a, const Matrix &b)
{
    func_00441F40(&result);
    func_00441F70(&result, &a, &b);
}

static inline s32 find(void *parts, const Key &key)
{
    Key name = key;
    return func_00256444(parts, (const Name &)name);
}

extern "C" s32 func_00602DC8(Actor *self, s128 key, Matrix *out)
{
    if (m2c_ee_eq128(key, D_0071B830)) {
        if (self->child)
            return func_00382F0C(self->child, out);
        *out = self->dragged;
        return true;
    }
    if (m2c_ee_eq128(key, D_0071B840)) {
        Matrix m = *func_0037A1CC(self->pose);
        *out = m;
        return true;
    }
    if (m2c_ee_eq128(key, D_0071B850)) {
        Matrix m = rotation(self->rotation);
        *out = m;
        return true;
    }
    if (m2c_ee_eq128(key, D_0071B860) || m2c_ee_eq128(key, D_0071B870) || m2c_ee_eq128(key, D_0071B880)) {
        Matrix joint;
        func_00441F40(&joint);
        if (!self->model)
            return false;
        void *parts = func_00268AA4(self->model);
        if (!parts) {
            Matrix m = self->base;
            *out = m;
            return true;
        }
        Name name;
        if (m2c_ee_eq128(key, D_0071B890))
            name = D_0071B8A0;
        else if (m2c_ee_eq128(key, D_0071B8C0))
            name = D_0071B8D0;
        else if (m2c_ee_eq128(key, D_0071B8F0))
            name = D_0071B900;
        else
            name = D_0071B920;
        s32 index = func_00256444(parts, name);
        if (index < 0) {
            Matrix result, base, offset, temp;
            base = self->base;
            translate(offset, temp, m2c_ee_vec4_bits(0.0f, 30.0f, 0.0f, 0.0f));
            multiply(result, base, offset);
            *out = result;
            return true;
        }
        func_00256490(parts, index, &joint);
        *out = joint;
        return true;
    }
    if (m2c_ee_eq128(key, D_0071B940)) {
        Matrix joint;
        func_00441F40(&joint);
        if (!self->model)
            return false;
        void *parts = func_00268AA4(self->model);
        s32 index;
        if (!parts || (index = find(parts, D_0071B950)) < 0) {
            Matrix base = self->base;
            *out = base;
            return true;
        }
        func_00256490(parts, index, &joint);
        *out = joint;
        return true;
    }
    return false;
}
