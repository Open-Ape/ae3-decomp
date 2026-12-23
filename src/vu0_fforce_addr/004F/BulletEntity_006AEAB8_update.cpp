/* matching device: -mvu0-use-vf1-vf31 for motion and orientation.
 * matching device: -fforce-addr also keeps the component address across the hit test. */
#include "game/entity/BulletEntity_006AEAB8.h"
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

struct Event {
    Entity *owner;
    s128 position, velocity, direction;
};

struct Contact {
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
void Entity_kill(Entity *);
void func_0028FFB0(Contact *, s128, s128, s32, f32, s32, s32);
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

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void BulletEntity_006AEAB8_update(BulletEntity_006AEAB8 *self)
{
    struct {
        union { Name empty; Effect effect; };
        s128 result;
    } work;
    Event event;
    Contact hit;
    Component w;
    Matrix pose, world, scale, tmp;
    f32 delta = D_00635488;
    self->motionTime += delta;
    if ((Model *)self->model) {
        /* matching device: retain the empty name in the effect scratch slot. */
        volatile Name &zero = work.empty;
        void *handle = ((Model *)self->model)->handle;
        /* matching device: keep the parameter load before clearing the name. */
        BulletParams *params = *(BulletParams *volatile *)&self->params;

        zero.a = 0;
        zero.b = 0;
        if (((const volatile Name &)params->motion).nonempty()) {
            if (self->motionTime >= func_0023CAE8(handle, 0))
                self->motionTime = 0.0f;
            func_0023C898(handle, self->motionTime);
        }
    }

    self->timeLeft -= delta;
    if (self->timeLeft <= 0.0f) {
        work.effect = (const Effect &)self->params->endEffect;
        func_00238C80(&work.result, (s128 &)self->location, &work.effect, (s128)self->direction, 1.0f);
        event.owner = self;
        event.position = (s128)self->location;
        event.velocity = (s128)self->velocity;
        event.direction = (s128 &)self->direction;
        func_00239494(&self->link, 1, event);
        Entity_kill(self);
        return;
    }

    func_0028FFB0(&hit, (s128)self->previous, (s128)self->location, (s32)self->source, self->params->wallRadius, 3, 0);
    if (hit.hit) {
        s32 stop = 1;
        /* matching device: set up the flag before loading the hit point. */
        while (0) {}
        s128 point = hit.point;
        (u8 &)self->hitWall = stop;
        /* matching device: keep the flag live through the byte store. */
        asm("" : : "r"(stop));
        (s128 &)self->wallNormal = hit.normal;
        self->location = (simd::Vector)point;
        return;
    }

    self->angle += self->params->angleSpeed * delta;

    Vec p = self->location;
    self->previous = p;
    Vec v = self->velocity;
    Vec step = __builtin_mips5900_vmulf(15, v, delta, v);
    self->location = __builtin_mips5900_vadd(15, p, step, p);
    if (func_001651E4(self->trail)) {
        /* matching device: retain the component reference on the stack. */
        w.axis = 3;
        w.value = (s128 *)&self->location;
        self->location = (simd::Vector)func_0044BD80((s128 &)self->location, w.axis, 1.0f);
        func_00441F40(&pose);
        /* matching device: vf0 supplies both inputs of the zero vector. */
        register Vec origin asm("vf0");
        Vec zero = __builtin_mips5900_vsub(15, origin, origin, origin);
        Vec reverse = __builtin_mips5900_vsub(15, zero, self->direction, zero);
        func_0015E104(&pose, (s128)reverse, (s128)self->location);
        void *out = func_001652A8(self->trail);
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
