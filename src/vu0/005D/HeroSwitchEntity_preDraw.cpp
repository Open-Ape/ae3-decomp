/* matching device: -mvu0-use-vf1-vf31 for the axis products. */
#include "game/entity/HeroSwitchEntity.h"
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
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *func_00359E74(Matrix *, v4sf);
}

static inline s128 AxisAngle(s128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    s128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return func_0044C3C8(scaled, fastCos(half));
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

struct Iterator { void **p; };
struct Range { Iterator first, last; void **limit; };
struct Fn {};
extern "C" {
extern s128 D_00718A20;
s32 func_0037EE30(void *, void *, s32);
Fn func_005DFC38(Iterator, Iterator, Fn);
Fn func_005252B0(Iterator, Iterator, Fn);
Entity *entities_find_0020B150(const simd::Octaword *);
void func_0038A5D0(void *, s128);
void func_00285774(s32, s128, f32, s32, s32);
}

extern "C" void HeroSwitchEntity_preDraw(HeroSwitchEntity *self)
{
    /* matching device: pack the angle and offset using the EE scalar lane helper. */
    Matrix m = Rotation(Euler(m2c_ee_vec4_bits(0.0f, self->angle, 0.0f, 0.0f)));
    func_0037EE30(self->panel, &m, 0);
    self->trigger.on = self->trigger.next;
    /* matching device: load each range end before its begin iterator. */
    Iterator lastModel = ((Range &)self->models).last;
    func_005DFC38(((Range &)self->models).first, lastModel, Fn());
    Iterator lastValue = ((Range &)self->values).last;
    func_005252B0(((Range &)self->values).first, lastValue, Fn());
    if (!self->target)
        self->target = entities_find_0020B150(&self->settings.target);
    if (self->trigger.value > 0.0f) {
        s128 value = func_0044BD3C(self->trigger.value, 0.0f, 0.0f, 0.0f);
        func_0038A5D0(self->target->query((u128)D_00718A20), value);
    }
    v4sf offset = F(m2c_ee_vec4_bits(10.0f, 0.0f, 0.0f, 0.0f));
    v4sf point = __builtin_mips5900_vadd(15, self->position, offset, self->position);
    func_00285774(4, Q(point), 4.0f, (s32)self, 0);
}
