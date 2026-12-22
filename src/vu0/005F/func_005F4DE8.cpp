#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Actor {
    u8 pad[0x2B0];
    void *model;
    u8 pad2B4[0x4C];
    Matrix base;
    Matrix dragged;
    u8 pose[0x40];
    Matrix pure;
    u8 pad400[4];
    s32 riders;
    s32 snaps;
    u8 pad40C[0x1AC];
    void *child;
};

extern "C" {
extern s128 D_0071AA80, D_0071AA90, D_0071AAA0, D_0071AAB0, D_0071AAC0, D_0071AAD0;
extern s128 D_0071AB00, D_0071AB30, D_0071AB80, D_0071AB90, D_0071ABA0;
extern Name D_0071AAE0, D_0071AB10, D_0071AB40, D_0071AB60, D_0071ABB0;
extern const char D_0071ABD0[];
void func_00441F40(Matrix *);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00268AA4(void *);
s32 func_00256444(void *, const Name &);
s32 func_00256490(void *, s32, Matrix *);
Matrix *func_0037FF04(void *);
void func_0037C384(Actor *);
s32 func_0037BBAC(const char *);
s32 func_00382F0C(void *, Matrix *);
}

static inline void translate(Matrix &copy, Matrix &m, s128 position)
{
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

static inline void scale(Matrix &m, s128 v)
{
    Vec d = (Vec)v;
    m.x = (s128)__builtin_mips5900_vsub(14, d, d, d);
    m.y = (s128)__builtin_mips5900_vsub(13, d, d, d);
    m.z = (s128)__builtin_mips5900_vsub(11, d, d, d);
    m.w = (s128)unit;
}

extern "C" s32 func_005F4DE8(Actor *self, s128 key, Matrix *out)
{
    Matrix joint;
    Name name;
    Matrix result, offset, temp;

    if (m2c_ee_eq128(key, D_0071AA80) && (self->snaps < 2 || self->riders < 2)) {
        *out = *func_0037FF04(self->pose);
        return true;
    }
    if (m2c_ee_eq128(key, D_0071AA90))
    {
        *out = self->base;
        return true;
    }
    if (m2c_ee_eq128(key, D_0071AAA0) || m2c_ee_eq128(key, D_0071AAB0) || m2c_ee_eq128(key, D_0071AAC0)) {
        if (self->riders >= 4 && self->snaps >= 4) {
            func_00441F40(&joint);
            if (!self->model)
                return false;
            void *parts = func_00268AA4(self->model);
            if (!parts)
            {
                *out = self->base;
                return true;
            }
            if (m2c_ee_eq128(key, D_0071AAD0))
                name = D_0071AAE0;
            else if (m2c_ee_eq128(key, D_0071AB00))
                name = D_0071AB10;
            else if (m2c_ee_eq128(key, D_0071AB30))
                name = D_0071AB40;
            else
                name = D_0071AB60;
            s32 index = func_00256444(parts, name);
            if (index < 0) {
                s128 shift = m2c_ee_vec4_bits(0, 30, 0, 0);
                func_00441F40(&temp);
                translate(offset, temp, shift);
                multiply(result, self->base, offset);
                *out = result;
                return true;
            }
            func_00256490(parts, index, &joint);
            *out = joint;
            return true;
        }
        func_00441F40(&offset);
        scale(offset, func_0044BD3C(0, 0, 0, 0));
        temp = offset;
        *out = temp;
        return true;
    }
    if (self->riders > 0 && self->snaps > 0) {
        if (m2c_ee_eq128(key, D_0071AB80)) {
            func_0037C384(self);
            if (func_0037BBAC(D_0071ABD0))
                return false;
            if (!self->child) {
                *out = self->dragged;
                return true;
            }
            return func_00382F0C(self->child, out);
        }
        if (m2c_ee_eq128(key, D_0071AB90)) {
            *out = self->pure;
            return true;
        }
        if (m2c_ee_eq128(key, D_0071ABA0)) {
            func_00441F40(&temp);
            if (!self->model)
                return false;
            void *parts = func_00268AA4(self->model);
            if (parts) {
                name = D_0071ABB0;
                s32 index = func_00256444(parts, name);
                if (index >= 0) {
                    func_00256490(parts, index, &temp);
                    *out = temp;
                    return true;
                }
            }
            *out = self->base;
            return true;
        }
        return false;
    }
    *out = *func_0037FF04(self->pose);
    return false;
}
