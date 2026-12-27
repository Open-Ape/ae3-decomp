/* matching device: -mvu0-use-vf1-vf31 for the orientation calculation. */
#include "game/entity/CannonEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Field names inferred from the transform updates and animation calls. */
struct Model {
    u8 pad[0xFC];
    void *handle;
};

extern "C" {
void Timer_advance(f32 *, f32);
void EntityStateMachine_update(void **);
void Timer_set(f32 *, f32);
f32 fastCos(f32);
f32 fastSin(f32);
s128 simd_withW(s128, f32);
s128 *EntityTransform_makeMatrix(void *);
f32 Timer_get(f32 *);
void Animator_setFirstTime(void *, f32);
f32 Animator_getLength(void *, s32);
f32 Timer_clamp(f32 *, f32, f32);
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

extern "C" void CannonEntity_update(CannonEntity *self)
{
    ++self->frames;
    Timer_advance(&self->time, 1.0f);
    EntityStateMachine_update((void **)self->states);

    f32 first, second;
    Timer_set(&first, 0.7853981853f);
    self->pitch = first;
    Timer_set(&second, self->settings.pitch);
    simd::Vector *position = &self->body.position;
    Vec forward = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    s128 scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    self->pitch = second;

    /* matching device: vf0 supplies the homogeneous origin. */
    register Vec origin asm("vf0");
    *position = origin;
    /* matching device: retain the first component across the second call. */
    register f32 x asm("s4") = fastCos(self->yaw);
    f32 z = fastSin(self->yaw);
    s128 xy = m2c_ee_ppacw_bits(0.0f, x);
    s128 zw = m2c_ee_ppacw_bits(1.0f, z);
    Vec dir = (Vec)m2c_ee_ppacw(zw, xy);
    Vec axis = Cross(forward, dir);
    f32 root = __builtin_sqrtf((Dot(forward, dir) + 1.0f) * 2.0f);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / root, axis);
    self->body.rotation = simd_withW((s128)axis, root * 0.5f);
    self->body.scale = scale;
    EntityTransform_makeMatrix(position);
    self->barrel.position = m2c_ee_vec4_bits(0.0f, 7.0f, 0.0f, 1.0f);
    self->barrel.position = m2c_ee_vec4_bits(0.0f, 54.0f, 0.0f, 1.0f);
    self->barrel.scale = m2c_ee_vec4_bits(10.0f, 10.0f, 20.0f, 1.0f);
    EntityTransform_makeMatrix(&self->barrel.position);

    void *handle = ((Model *)self->barrelModel)->handle;
    Animator_setFirstTime(handle, Timer_get(&self->barrelTime));
    Timer_advance(&self->barrelTime, 1.0f);
    Timer_clamp(&self->barrelTime, 0.0f, Animator_getLength(handle, 0));
}
