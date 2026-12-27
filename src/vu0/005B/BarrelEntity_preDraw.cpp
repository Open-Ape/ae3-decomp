#include "game/entity/BarrelEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline s128 Q(v4sf a) { return (s128)a; }
static inline s128 Q(v4si a) { return (s128)a; }
static inline v4sf F(s128 a) { return (v4sf)a; }

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    s128 zw;
    /* matching device: interleave the two low float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: interleave the two high float lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    s128 q;
};

extern "C" void Matrix_construct(void *);
struct Matrix {
    Vec4 r[4];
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

extern "C" {
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s32 Model_setMatrix(void *, void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct Model { u8 pad[0x30]; u8 active; };
extern "C" {
extern char D_00715C20[], D_00715C88[];
void EntityTransform_construct(BarrelEntityTransform *);
void luaParam_setNamespace(const char *);
Matrix *EntityTransform_makeMatrix(BarrelEntityTransform *);
f32 Timer_get(f32 *);
f32 luaParam_getNumber(const char *, f32);
void collision_addSphere(s32, s128, f32, s32, s32);
void TrapShadow_draw(void *, Matrix *, BarrelEntity *);
int BarrelEntity_getPathMatrix(BarrelEntity *, Matrix *, f32);
}

extern "C" void BarrelEntity_preDraw(BarrelEntity *self)
{
    Matrix m;
    if (!self->frames)
        return;
    self->drawn = 1;
    (s128 &)self->position = (s128 &)self->transform.position;
    BarrelEntityTransform pose;
    EntityTransform_construct(&pose);
    (s128 &)pose.position = (s128 &)self->transform.position;
    if (!self->settings.fixedAxis) {
        luaParam_setNamespace(D_00715C20);
        f32 speed = self->settings.spin;
        Matrix *base = EntityTransform_makeMatrix(&pose);
        m = *base * Rotation((s128 &)self->rotation) *
            Rotation(Euler(MakeVec4(Timer_get(&self->time) * speed * 10.0f, 0.0f, 0.0f, 0.0f)));
        Model_setMatrix(self->model, &m);
    } else {
        BarrelEntity_getPathMatrix(self, &m, Timer_get(&self->pathTime));
        Model_setMatrix(self->model, &m);
    }
    ((Model *)self->model)->active = 1;
    (s128 &)self->position = (s128 &)self->transform.position;
    luaParam_setNamespace(D_00715C20);
    f32 radius = luaParam_getNumber(D_00715C88, self->settings.radius);
    collision_addSphere(1, (s128 &)self->transform.position, radius, (s32)self, 0);
    collision_addSphere(4, (s128 &)self->transform.position, radius, (s32)self, 0);
    if (self->shape)
        TrapShadow_draw(self->shape, &m, self);
}
