/* matching device: -mvu0-use-vf1-vf31 for the axis products. */
#include "game/entity/HeroSwitchEntity.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline s128 Q(v4sf a) { return (s128)a; }
static inline v4sf F(s128 a) { return (v4sf)a; }

extern "C" void Matrix_construct(void *);
struct Matrix {
    s128 r[4];
    Matrix() { Matrix_construct(this); }
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v4sf);
f32 simd_getY(v4sf);
f32 simd_getZ(v4sf);
s128 simd_withW(s128, f32);
v4sf simd_multiplyQuaternions(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_fromQuaternion(Matrix *, v4sf);
}

static inline s128 AxisAngle(s128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    s128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return simd_withW(scaled, fastCos(half));
}

static inline s128 Euler(s128 angle)
{
    s128 axis = simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f);
    s128 x = AxisAngle(axis, simd_getX(F(angle)));
    axis = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 y = AxisAngle(axis, simd_getY(F(angle)));
    axis = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 z = AxisAngle(axis, simd_getZ(F(angle)));
    return Q(simd_multiplyQuaternions(simd_multiplyQuaternions(F(z), F(y)), F(x)));
}

static inline Matrix Rotation(s128 q)
{
    Matrix tmp;
    return *Matrix_fromQuaternion(&tmp, F(q));
}

struct Iterator { void **p; };
struct Range { Iterator first, last; void **limit; };
struct Fn {};
extern "C" {
extern s128 D_00718A20; /* "ValueIfc" */
s32 EntityModel_setExtraMatrix(void *, void *, s32);
Fn EntityModels_preDraw(Iterator, Iterator, Fn);
Fn TrackList_preDraw(Iterator, Iterator, Fn);
Entity *entities_findByName(const simd::Octaword *);
void ValueInterface_reqImm(void *, s128);
void collision_addSphere(s32, s128, f32, s32, s32);
}

extern "C" void HeroSwitchEntity_preDraw(HeroSwitchEntity *self)
{
    /* matching device: pack the angle and offset using the EE scalar lane helper. */
    Matrix m = Rotation(Euler(m2c_ee_vec4_bits(0.0f, self->angle, 0.0f, 0.0f)));
    EntityModel_setExtraMatrix(self->panel, &m, 0);
    self->trigger.on = self->trigger.next;
    /* matching device: load each range end before its begin iterator. */
    Iterator lastModel = ((Range &)self->models).last;
    EntityModels_preDraw(((Range &)self->models).first, lastModel, Fn());
    Iterator lastValue = ((Range &)self->values).last;
    TrackList_preDraw(((Range &)self->values).first, lastValue, Fn());
    if (!self->target)
        self->target = entities_findByName(&self->settings.target);
    if (self->trigger.value > 0.0f) {
        s128 value = simd_Vector_make(self->trigger.value, 0.0f, 0.0f, 0.0f);
        ValueInterface_reqImm(self->target->query((u128)D_00718A20), value);
    }
    v4sf offset = F(m2c_ee_vec4_bits(10.0f, 0.0f, 0.0f, 0.0f));
    v4sf point = __builtin_mips5900_vadd(15, self->position, offset, self->position);
    collision_addSphere(4, Q(point), 4.0f, (s32)self, 0);
}
