/* Draws a pickup: blinks it while it runs out, spins and scales its model, and
 * draws its ground shadow. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix {
    s128 row[4];
};
struct Model { u8 pad[0x30]; u8 visible; };
struct Pickup {
    u8 pad00[0x2C];
    s32 kind, nextKind;
    Model *model;
    u8 pad38[0x50 - 0x38];
    u8 sound[0x40];
    s32 delay;
    u8 pad94[4];
    s32 steps;
    u8 pad9C[4];
    s128 position;
    s128 velocity;
    s128 up;
    f32 phase, rate, base;
    u8 hit, tested;
    u8 padDE[2];
    Matrix ground;
    f32 height, spread;
    u8 pad128[3];
    u8 timed, visible, animating;
    u8 pad12E[0x140 - 0x12E];
    s128 scale;
    u8 pad150[8];
    f32 remaining, radius, opacity, shade;
    s32 ticks;
    u8 pad16C[8];
    f32 bob;
    u8 pad178[8];
};

extern "C" {
extern f32 D_00647890[];
void func_00246604(void *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
Matrix *func_004585E0(Matrix *, s128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044C3C8(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00267F8C(Model *, Matrix *);
void func_00207388(s128, s32);
void func_00285E60(Matrix *, f32, f32);
void func_00285EEC(s128, s32, f32, f32);
void func_004D4298(Pickup *self);
}

/* matching device: min.s */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline s128 scaled(s128 v, f32 s)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vec)v, s, __builtin_mips5900_vpromotef(s));
}

static inline s128 axisQuaternion(s128 axis, f32 half)
{
    s128 v = scaled(axis, func_0036DA14(half));
    return func_0044C3C8(v, func_0036DBF4(half));
}
static inline Matrix quaternionMatrix(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, q));
}
static inline Matrix scaleMatrix(s128 scale)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_004585E0(&m, scale));
}
static inline Matrix rotationMatrix(s128 axis, f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    m = quaternionMatrix(axisQuaternion(axis, angle * 0.5f));
    return Matrix(m);
}
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

void func_004D4298(Pickup *self)
{
    func_00246604(self->sound);
    if (self->delay > 0 || !self->visible) {
        if (self->model && self->timed)
            self->model->visible = 0;
        return;
    }
    if (self->steps > 0)
        self->opacity = minimum(self->steps * (1.0f / 5.0f), 1.0f);
    if (self->model) {
        s32 show = 1;
        if (self->timed) {
            if (self->remaining < 0.75f)
                show = (self->ticks >> 1) & 1;
            else if (self->remaining < 2.0f)
                show = (self->ticks >> 2) & 1;
        }
        self->model->visible = show;
        Matrix world = rotationMatrix(self->up, self->phase * 6.2831855f) * scaleMatrix(scaled(self->scale, self->opacity));
        f32 base = self->base;
        if (self->kind != self->nextKind)
            base = D_00647890[self->kind];
        s128 position = func_0044C3C8(self->position, 1.0f);
        Vec offset = (Vec)func_0044BD3C(0.0f, self->bob + base, 0.0f, 0.0f);
        Model *model = self->model;
        /* matching device: load the model before the VU0 addition. */
        asm("" : "+j"(offset) : "r"(model));
        world.row[3] = (s128)__builtin_mips5900_vadd(15, (Vec)position, offset, (Vec)position);
        func_00267F8C(model, &world);
    } else {
        func_00207388(self->position, self->kind);
    }
    if (self->height > 0.0f) {
        f32 size = self->opacity * self->shade * self->height;
        if (self->tested) {
            if (self->hit) {
                Matrix ground = self->ground;
                func_00285E60(&ground, size, self->spread);
            }
        } else {
            func_00285EEC(self->position, 0, size, 30.0f);
        }
    }
}
