/* matching device: -mvu0-use-vf1-vf31 for the orientation calculation. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Field names inferred from the transform updates and animation calls. */
struct Model {
    u8 pad[0xFC];
    void *handle;
};

struct State {
    u8 pad0[0x250];
    f32 initial;
    u8 pad254[0x300 - 0x254];
    s32 count;
    f32 elapsed;
    u8 pad308[0x380 - 0x308];
    Vec position;
    s128 rotation, scale;
    u8 pad3B0[0x3F0 - 0x3B0];
    s128 offset, otherRotation, size;
    u8 pad420[0x464 - 0x420];
    f32 angle, value;
    u8 pad46C[0x480 - 0x46C];
    void **object;
    u8 pad484[0x9EC - 0x484];
    Model *model;
    f32 time;
};

extern "C" {
void func_0037A738(f32 *, f32);
void func_00378728(void **);
void func_0037A6DC(f32 *, f32);
f32 func_0036DBF4(f32);
f32 func_0036DA14(f32);
s128 func_0044C3C8(s128, f32);
s128 *func_0037A1CC(void *);
f32 func_0037A6E4(f32 *);
void func_0023C898(void *, f32);
f32 func_0023CAE8(void *, s32);
f32 func_0037A75C(f32 *, f32, f32);
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

extern "C" void func_005C9A70(State *self)
{
    ++self->count;
    func_0037A738(&self->elapsed, 1.0f);
    func_00378728(self->object);

    f32 first, second;
    func_0037A6DC(&first, 0.7853981853f);
    self->value = first;
    func_0037A6DC(&second, self->initial);
    Vec *position = &self->position;
    Vec forward = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    s128 scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    self->value = second;

    /* matching device: vf0 supplies the homogeneous origin. */
    register Vec origin asm("vf0");
    *position = origin;
    /* matching device: retain the first component across the second call. */
    register f32 x asm("s4") = func_0036DBF4(self->angle);
    f32 z = func_0036DA14(self->angle);
    s128 xy = m2c_ee_ppacw_bits(0.0f, x);
    s128 zw = m2c_ee_ppacw_bits(1.0f, z);
    Vec dir = (Vec)m2c_ee_ppacw(zw, xy);
    Vec axis = Cross(forward, dir);
    f32 root = __builtin_sqrtf((Dot(forward, dir) + 1.0f) * 2.0f);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / root, axis);
    self->rotation = func_0044C3C8((s128)axis, root * 0.5f);
    self->scale = scale;
    func_0037A1CC(position);
    self->offset = m2c_ee_vec4_bits(0.0f, 7.0f, 0.0f, 1.0f);
    self->offset = m2c_ee_vec4_bits(0.0f, 54.0f, 0.0f, 1.0f);
    self->size = m2c_ee_vec4_bits(10.0f, 10.0f, 20.0f, 1.0f);
    func_0037A1CC(&self->offset);

    void *handle = self->model->handle;
    func_0023C898(handle, func_0037A6E4(&self->time));
    func_0037A738(&self->time, 1.0f);
    func_0037A75C(&self->time, 0.0f, func_0023CAE8(handle, 0));
}
