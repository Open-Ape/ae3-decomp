#include "common.h"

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

/* Field roles inferred from the transform and model calls. */
struct Model { u8 pad[0x30]; u8 active; };
struct Obj {
    u8 pad[0x30];
    s128 position;
    u8 pad2[0x1C];
    f32 counter;
    u8 padCounter[0xA8];
    f32 radius;
    u8 flag;
    u8 pad3[0x33];
    f32 speed;
    u8 pad4[0x2C];
    s128 origin;
    u8 pad5[0x60];
    u8 active;
    s32 visible;
    s32 field;
    Model *model;
    u8 pad6[0x70];
    s128 quat;
    f32 clock;
    u8 padClock[4];
    void *component;
};
struct Pose { s128 pos; u8 pad[0x60]; };
extern "C" {
extern char D_00715C20[], D_00715C88[];
void func_00379864(Pose *);
void func_0037C0D8(const char *);
Matrix *func_0037A1CC(Pose *);
f32 func_0037A6E4(f32 *);
f32 func_0037B960(const char *, f32);
void func_00285774(s32, s128, f32, s32, s32);
void func_00384EF8(void *, Matrix *, Obj *);
int func_005BE3C8(Obj *, Matrix *, f32);
}

extern "C" void func_005BD9A8(Obj *self)
{
    Matrix m;
    if (!self->visible)
        return;
    self->active = 1;
    self->position = self->origin;
    Pose pose;
    func_00379864(&pose);
    pose.pos = self->origin;
    if (!self->flag) {
        func_0037C0D8(D_00715C20);
        f32 speed = self->speed;
        Matrix *base = func_0037A1CC(&pose);
        m = *base * Rotation(self->quat) *
            Rotation(Euler(MakeVec4(func_0037A6E4(&self->clock) * speed * 10.0f, 0.0f, 0.0f, 0.0f)));
        func_00267F8C(self->model, &m);
    } else {
        func_005BE3C8(self, &m, func_0037A6E4(&self->counter));
        func_00267F8C(self->model, &m);
    }
    self->model->active = 1;
    self->position = self->origin;
    func_0037C0D8(D_00715C20);
    f32 radius = func_0037B960(D_00715C88, self->radius);
    func_00285774(1, self->origin, radius, (s32)self, 0);
    func_00285774(4, self->origin, radius, (s32)self, 0);
    if (self->component)
        func_00384EF8(self->component, &m, self);
}
