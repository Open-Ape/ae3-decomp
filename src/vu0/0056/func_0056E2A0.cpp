/* matching device: -mvu0-use-vf1-vf31 for the matrix operations and the VU constant. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { Vec r[4]; };
struct Model { u8 pad[0xA1]; u8 flag; };
struct Source {
    virtual ~Source();
    virtual void get(Matrix *);
    virtual s32 lookup(u128, Matrix *);
};
struct Handle { s32 id; };
extern "C" {
void func_00441F40(Matrix *);
s32 EntityHandle_isValid(Handle *);
Source *func_0020B468(Handle *);
void func_00276234(Model *, Vec *);
void func_00276538(Model *, Vec);
}

/* matching device: accumulate the transform in the VU accumulator. */
static inline Vec transform(Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, p);
}

/* matching device: reserve the destination before defining XYW, then Z. */
static inline Vec axisZ()
{
    Vec v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

/* matching device: use a separate product and scale the input by Q. */
static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Layout inferred from the optional source and model accesses. */
struct Owner { u8 pad[0x14]; Model *model; };
struct Object { void *vt; Owner *owner; u8 pad[0x18]; Handle handle; s32 unused; Source *src; };
extern "C" {
extern u128 D_00707730;
void func_00275F78(Model *, Matrix *);

void func_0056E2A0(Object *self)
{
    Matrix m;
    func_00441F40(&m);
    Handle *slot = &self->handle;
    if (self->src)
        self->src->get(&m);
    else if (EntityHandle_isValid(slot))
        func_0020B468(slot)->lookup(D_00707730, &m);
    else
        return;

    m.r[0] = normalize(m.r[0]);
    m.r[1] = normalize(m.r[1]);
    Vec last = normalize(m.r[2]);
    /* matching device: finish the last scale before the owner load and keep a1 free until then. */
    asm("" : "+r"(self) : "j"(last) : "a1");
    Model *model = self->owner->model;

    m.r[2] = last;
    model->flag = 0;
    func_00276234(model, &m.r[3]);
    func_00276538(model, transform(m, axisZ()));
    func_00275F78(model, &m);
}
}
