/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix { s128 rows[4]; };
struct Bounds { s128 position, rotation, size, pad[4]; };
struct View {
    u8 pad[0x30];
    s128 position;
};
struct Self {
    u8 pad[0xF0];
    Bounds first, second;
    u8 pad1D0[4];
    f32 amount;
    u8 pad1D8[8];
    void *object;
};

extern "C" {
s32 func_0037A7AC();
void func_00379EF8(Bounds *, s128, s32);
s128 func_0037A948();
s128 func_0037A350(Bounds *);
void func_003791FC(s128, s128, s128, s128);
View *func_003216BC();
Matrix *func_0037A1CC(Bounds *);
void func_00441F40(Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
s128 func_0044C3C8(s128, f32);
s128 func_00468E24(const Matrix *, s128);
s128 func_0047DACC(s128, f32);
void func_003794F8(s128, s128, f32);
void func_00378640(void *);
}

/* matching device: pack four scalar lanes with the EE word operations. */
static inline s128 color4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* matching device: keep the comparison as a bool. */
static inline bool above(f32 value, f32 limit)
{
    return value > limit;
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_00359F44(&tmp, &m);
}

static inline s128 scale(s128 v, f32 k)
{
    Vec r = (Vec)v;
    return (s128)__builtin_mips5900_vmulf(15, r, k, r);
}

static inline s128 add(s128 a, s128 b)
{
    Vec r = (Vec)b;
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, r, r);
}

extern "C" void func_005E7144(Self *self)
{
    if ((u8)func_0037A7AC()) {
        func_00379EF8(&self->first, color4(1.0f, 0.0f, 0.0f, 1.0f), 0);
        func_00379EF8(&self->second, above(self->amount, 0.1f) ? color4(1.0f, 0.0f, 1.0f, 1.0f)
                                                       : color4(0.0f, 1.0f, 0.0f, 1.0f), 0);
        func_003791FC(func_0037A948(), add(func_0037A948(), scale(func_0037A350(&self->first), 20.0f)), color4(0.0f, 0.0f, 1.0f, 1.0f), color4(1.0f, 1.0f, 1.0f, 1.0f));
        s128 color = color4(1.0f, 0.0f, 0.0f, 1.0f);
        View *view = func_003216BC();
        Matrix m = *func_0037A1CC(&self->first);
        Matrix inv = inverse(m);
        s128 local = func_00468E24(&inv, func_0044C3C8(func_0044C3C8(view->position, 1.0f), 1.0f));
        func_003794F8(func_00468E24(&m, func_0047DACC(local, 0.0f)), color, 15.0f);
    }
    func_00378640(self->object);
}
