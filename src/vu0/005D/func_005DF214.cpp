/* matching device: -mvu0-use-vf1-vf31 for the axis products. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline s128 Q(v4sf a) { return (s128)a; }
static inline v4sf F(s128 a) { return (v4sf)a; }

extern "C" void func_00441F40(void *);
struct Matrix {
    s128 r[4];
    Matrix() { func_00441F40(this); }
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00359E74(Matrix *, v4sf);
}

static inline s128 AxisAngle(s128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = func_0036DA14(half);
    v4sf xyz = F(axis);
    s128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline s128 Euler(s128 angle)
{
    s128 axis = func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f);
    s128 x = AxisAngle(axis, func_0044C39C(F(angle)));
    axis = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 y = AxisAngle(axis, func_0044C3A8(F(angle)));
    axis = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    s128 z = AxisAngle(axis, func_0044C3B8(F(angle)));
    return Q(func_0044C3DC(func_0044C3DC(F(z), F(y)), F(x)));
}

static inline Matrix Rotation(s128 q)
{
    Matrix tmp;
    return *func_00359E74(&tmp, F(q));
}

/* Object layout inferred from the model, iterator and stage calls. */
struct Iterator { void **p; };
struct Range { Iterator first, last; void **limit; };
struct Fn {};
struct Registry {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void *find(s128) = 0;
};
struct Object {
    u8 pad[0x30];
    v4sf position;
    u8 gap40[0x60];
    s128 key[2];
    u8 gapC0[8];
    s32 *model;
    Range models, effects;
    u8 gapE4[0x14];
    u8 active;
    u8 gapF9[0xB];
    f32 amount;
    u8 enabled;
    u8 gap109[7];
    f32 angle;
    u8 gap114[0xC];
    Registry *registry;
};
extern "C" {
extern s128 D_00718A20;
s32 func_0037EE30(s32 *, void *, s32);
Fn func_005DFC38(Iterator, Iterator, Fn);
Fn func_005252B0(Iterator, Iterator, Fn);
Registry *func_0020B150(const void *);
void func_0038A5D0(void *, s128);
void func_00285774(s32, s128, f32, s32, s32);
}

extern "C" void func_005DF214(Object *self)
{
    /* matching device: pack the angle and offset using the EE scalar lane helper. */
    Matrix m = Rotation(Euler(m2c_ee_vec4_bits(0.0f, self->angle, 0.0f, 0.0f)));
    func_0037EE30(self->model, &m, 0);
    self->active = self->enabled;
    /* matching device: load each range end before its begin iterator. */
    Iterator modelsEnd = self->models.last;
    func_005DFC38(self->models.first, modelsEnd, Fn());
    Iterator effectsEnd = self->effects.last;
    func_005252B0(self->effects.first, effectsEnd, Fn());
    if (!self->registry)
        self->registry = func_0020B150(self->key);
    if (self->amount > 0.0f) {
        s128 value = func_0044BD3C(self->amount, 0.0f, 0.0f, 0.0f);
        func_0038A5D0(self->registry->find(D_00718A20), value);
    }
    v4sf offset = F(m2c_ee_vec4_bits(10.0f, 0.0f, 0.0f, 0.0f));
    v4sf point = __builtin_mips5900_vadd(15, self->position, offset, self->position);
    func_00285774(4, Q(point), 4.0f, (s32)self, 0);
}
