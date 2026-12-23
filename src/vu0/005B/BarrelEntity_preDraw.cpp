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

extern "C" void func_00441F40(void *);
struct Matrix {
    Vec4 r[4];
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

extern "C" {
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00267F8C(void *, void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Model { u8 pad[0x30]; u8 active; };
extern "C" {
extern char D_00715C20[], D_00715C88[];
void func_00379864(BarrelEntityTransform *);
void func_0037C0D8(const char *);
Matrix *func_0037A1CC(BarrelEntityTransform *);
f32 Timer_get(f32 *);
f32 func_0037B960(const char *, f32);
void func_00285774(s32, s128, f32, s32, s32);
void func_00384EF8(void *, Matrix *, BarrelEntity *);
int func_005BE3C8(BarrelEntity *, Matrix *, f32);
}

extern "C" void BarrelEntity_preDraw(BarrelEntity *self)
{
    Matrix m;
    if (!self->frames)
        return;
    self->drawn = 1;
    (s128 &)self->position = (s128 &)self->transform.position;
    BarrelEntityTransform pose;
    func_00379864(&pose);
    (s128 &)pose.position = (s128 &)self->transform.position;
    if (!self->settings.fixedAxis) {
        func_0037C0D8(D_00715C20);
        f32 speed = self->settings.spin;
        Matrix *base = func_0037A1CC(&pose);
        m = *base * Rotation((s128 &)self->rotation) *
            Rotation(Euler(MakeVec4(Timer_get(&self->time) * speed * 10.0f, 0.0f, 0.0f, 0.0f)));
        func_00267F8C(self->model, &m);
    } else {
        func_005BE3C8(self, &m, Timer_get(&self->pathTime));
        func_00267F8C(self->model, &m);
    }
    ((Model *)self->model)->active = 1;
    (s128 &)self->position = (s128 &)self->transform.position;
    func_0037C0D8(D_00715C20);
    f32 radius = func_0037B960(D_00715C88, self->settings.radius);
    func_00285774(1, (s128 &)self->transform.position, radius, (s32)self, 0);
    func_00285774(4, (s128 &)self->transform.position, radius, (s32)self, 0);
    if (self->shape)
        func_00384EF8(self->shape, &m, self);
}
