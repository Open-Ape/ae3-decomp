#include "game/entity/HugeSpecterEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack scalar pairs with EE ppacw */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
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
Matrix *Matrix_fromQuaternion(Matrix *, u128);
}

static inline u128 AxisAngle(u128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return simd_withW(scaled, fastCos(half));
}

static inline u128 Euler(u128 angle)
{
    u128 axis = Q((v4si)simd_Vector_make(1.0f,0.0f,0.0f,0.0f));
    u128 x = AxisAngle(axis, simd_getX(F(angle)));
    axis = Q((v4si)simd_Vector_make(0.0f,1.0f,0.0f,0.0f));
    u128 y = AxisAngle(axis, simd_getY(F(angle)));
    axis = Q((v4si)simd_Vector_make(0.0f,0.0f,1.0f,0.0f));
    u128 z = AxisAngle(axis, simd_getZ(F(angle)));
    return Q(simd_multiplyQuaternions(simd_multiplyQuaternions(F(z), F(y)), F(x)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *Matrix_fromQuaternion(&tmp, q);
}

static inline f32 reduce_period(f32 value, f32 period) {
    f32 q = value / period;
    /* matching device: convert using the EE rounding mode */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline f32 wrap_angle(f32 angle) {
    if (angle < 0.0f) {
        return reduce_period(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return reduce_period(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline void wrap(f32 &angle) { angle = wrap_angle(angle); }
struct Fn {};
struct iterator { void **p; };
extern "C" {
void EntityStateMachine_update(void **);
f32 hugeSpecter_wrapAngle(f32);
void HugeSpecterEntity_updateTurn(HugeSpecterEntity *);
void HugeSpecterEntity_updateHover(HugeSpecterEntity *);
s32 EntityModel_setExtraMatrix(void *,Matrix *,s32);
Fn EntityModels_update(iterator,iterator,Fn);
}

extern "C" void HugeSpecterEntity_update(HugeSpecterEntity *self)
{
    EntityStateMachine_update(self->states);
    EntityStateMachine_update(self->turnStates);
    self->swayAngles = __builtin_mips5900_vadd(15,self->swayAngles,self->swayStep,self->swayAngles);
    f32 x = hugeSpecter_wrapAngle(simd_getX(self->swayAngles));
    f32 y = hugeSpecter_wrapAngle(simd_getY(self->swayAngles));
    f32 z = hugeSpecter_wrapAngle(simd_getZ(self->swayAngles));
    self->swayAngles = (v4sf)simd_Vector_make(x, y, z, 0.0f);
    u128 width = self->swayWidth;
    f32 sx = fastCos(simd_getX(self->swayAngles));
    f32 sy = fastSin(simd_getY(self->swayAngles));
    f32 sz = fastCos(simd_getZ(self->swayAngles));
    v4sf v = (v4sf)simd_Vector_make(sx, sy, sz, 0.0f);
    /* matching device: use the direction register for the VU product */
    v4sf dir = v;
    v4sf factor = F(width);
    asm("vmul.xyzw %0,%1,%0" : "+j"(dir) : "j"(factor));
    self->sway = dir;
    HugeSpecterEntity_updateTurn(self);
    self->yaw += self->spin;
    wrap(self->yaw);
    HugeSpecterEntity_updateHover(self);
    Matrix m = Rotation(Euler(MakeVec4(0.0f,self->yaw,0.0f,0.0f)));
    EntityModel_setExtraMatrix(self->firstModel,&m,1);
    EntityModel_setExtraMatrix(self->secondModel,&m,1);
    iterator last = (iterator &)self->modelsEnd;
    iterator first = (iterator &)self->models;
    EntityModels_update(first,last,Fn());
}
