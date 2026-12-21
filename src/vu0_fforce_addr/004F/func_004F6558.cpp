/* matching device: -mvu0-use-vf1-vf31 for motion and orientation.
 * matching device: -fforce-addr also keeps the component address across the hit test. */
#include "common.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name {
    s128 a, b;
    int nonempty() const volatile
    {
        bool empty = EQ128_ZERO(a) && EQ128_ZERO(b);
        return !empty;
    }
};

struct Effect { u8 bytes[0x20]; } __attribute__((aligned(16)));
struct Matrix { s128 row[4]; };
struct Component { s128 *value; s32 axis; };
struct Model {
    u8 pad[0xFC];
    void *handle;
};

/* Inferred from the collision, expiry and transform updates. */
struct Params {
    u8 pad0[0x20];
    /* matching device: read the name after the empty-name stores. */
    volatile Name key;
    u8 pad40[0x80];
    Effect effect;
    u8 padE0[0xC0];
    f32 radius;
    u8 pad1A4[8];
    f32 scale;
    u8 pad1B0[12];
    f32 rate;
};

struct Object {
    u8 pad0[0x60];
    s128 position, previous, direction, velocity;
    u8 padA0[0x10];
    f32 time, remaining, angle;
    Params *params;
    s32 fieldC0;
    u8 event[0x14];
    u8 stopped;
    u8 padD9[7];
    s128 normal;
    s32 fieldF0, filter;
    u8 padF8[12];
    Model *model;
    u16 transform[2];
};

struct Event {
    Object *owner;
    s128 position, velocity, direction;
};

struct Hit {
    s128 point, normal;
    u8 pad20[12];
    u8 hit;
};

extern "C" {
extern f32 D_00635488;
f32 func_0023CAE8(void *, s32);
void func_0023C898(void *, f32);
s32 func_00238C80(void *, s128, const Effect *, s128, f32);
void func_00239494(void *, u32, Event);
void func_0020AF68(Object *);
void func_0028FFB0(Hit *, s128, s128, s32, f32, s32, s32);
s32 func_001651E4(u16 *);
s128 func_0044BD80(s128, s32, f32);
void func_00441F40(Matrix *);
void func_0015E104(Matrix *, s128, s128);
void *func_001652A8(u16 *);
s128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_004585E0(Matrix *, s128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0015DF6C(void *, const Matrix *);
}

extern "C" void func_004F6558(Object *self)
{
    struct {
        union { Name empty; Effect effect; };
        s128 result;
    } work;
    Event event;
    Hit hit;
    Component w;
    Matrix pose, world, scale, tmp;
    f32 delta = D_00635488;
    self->time += delta;
    if (self->model) {
        /* matching device: retain the empty name in the effect scratch slot. */
        volatile Name &zero = work.empty;
        void *handle = self->model->handle;
        /* matching device: keep the parameter load before clearing the name. */
        Params *params = *(Params *volatile *)&self->params;

        zero.a = 0;
        zero.b = 0;
        if (params->key.nonempty()) {
            if (self->time >= func_0023CAE8(handle, 0))
                self->time = 0.0f;
            func_0023C898(handle, self->time);
        }
    }

    self->remaining -= delta;
    if (self->remaining <= 0.0f) {
        work.effect = self->params->effect;
        func_00238C80(&work.result, self->position, &work.effect, self->direction, 1.0f);
        event.owner = self;
        event.position = self->position;
        event.velocity = self->velocity;
        event.direction = self->direction;
        func_00239494(self->event, 1, event);
        func_0020AF68(self);
        return;
    }

    func_0028FFB0(&hit, self->previous, self->position, self->filter, self->params->radius, 3, 0);
    if (hit.hit) {
        s32 stop = 1;
        /* matching device: set up the flag before loading the hit point. */
        while (0) {}
        s128 point = hit.point;
        self->stopped = stop;
        /* matching device: keep the flag live through the byte store. */
        asm("" : : "r"(stop));
        self->normal = hit.normal;
        self->position = point;
        return;
    }

    self->angle += self->params->rate * delta;

    Vec p = (Vec)self->position;
    self->previous = (s128)p;
    Vec v = (Vec)self->velocity;
    Vec step = __builtin_mips5900_vmulf(15, v, delta, v);
    self->position = (s128)__builtin_mips5900_vadd(15, p, step, p);
    if (func_001651E4(self->transform)) {
        /* matching device: retain the component reference on the stack. */
        w.axis = 3;
        w.value = &self->position;
        self->position = func_0044BD80(self->position, w.axis, 1.0f);
        func_00441F40(&pose);
        /* matching device: vf0 supplies both inputs of the zero vector. */
        register Vec origin asm("vf0");
        Vec zero = __builtin_mips5900_vsub(15, origin, origin, origin);
        Vec reverse = __builtin_mips5900_vsub(15, zero, (Vec)self->direction, zero);
        func_0015E104(&pose, (s128)reverse, self->position);
        void *out = func_001652A8(self->transform);
        f32 factor = self->params->scale;
        func_00441F40(&tmp);
        scale = *func_004585E0(&tmp, func_0044BD3C(factor, factor, factor, 0.0f));
        func_00441F40(&world);
        /* matching device: set the destination before the left operand. */
        register Matrix *arg asm("a1") = &pose;
        /* matching device: preserve the left operand in a1 across address setup. */
        asm("" : "+r"(arg));
        func_00441F70(&world, arg, &scale);
        func_0015DF6C(out, &world);
    }
}
