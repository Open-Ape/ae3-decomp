/* matching device: -mvu0-use-vf1-vf31 for motion and orientation. */
#include "game/entity/ParalyzerEntity.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix { s128 row[4]; };
struct Component { s128 *value; s32 axis; };

struct Heart {
    u8 pad[0x30];
    u8 visible;
};

extern "C" {
extern f32 D_00635488;
void Entity_kill(Entity *);
s32 func_001651E4(u16 *);
s128 func_0044BD80(s128, s32, f32);
void func_00441F40(Matrix *);
void func_0015E104(Matrix *, s128, s128);
void *func_001652A8(u16 *);
void func_0015DF6C(void *, const Matrix *);
f32 fastSin(f32);
}

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void ParalyzerEntity_update(ParalyzerEntity *self)
{
    Component w;
    Matrix pose;
    self->time += D_00635488;
    f32 interval = self->flightTime * 0.25f;
    f32 distance = self->speed * self->time;
    distance = distance <? self->params->distance;
    Vec d = self->direction;
    Vec p = self->start;
    Vec step = __builtin_mips5900_vmulf(15, d, distance, d);
    self->tip = __builtin_mips5900_vadd(15, p, step, p);
    bool any = false;
    for (s32 i = 0; i < 4; i++) {
        f32 t = self->time - interval * i;
        ((Heart *)self->models[i])->visible = 1;
        if (t < 0.0f || t > self->params->heartTime || t * self->speed > self->params->distance) {
            ((Heart *)self->models[i])->visible = 0;
        } else {
            any = true;
            f32 phase = 6.0f;
            Vec d = self->direction;
            Vec p = self->start;
            Vec offset = __builtin_mips5900_vmulf(15, d, t * self->speed, d);
            /* matching device: keep the origin and offset live through the frequency load. */
            asm("" : "+f"(phase) : "j"(p), "j"(offset));
            self->points[i] = __builtin_mips5900_vadd(15, p, offset, p);
            self->sizes[i] = 0.7f;
            self->sizes[i] *= fastSin(t * phase);
            self->sizes[i] *= fastSin(t * 8.4f);
            self->sizes[i] += self->params->radius;
            self->sizes[i] *= fastSin(t * 1.57079637f);
        }
    }
    if (!any)
        Entity_kill(self);
    if (func_001651E4(self->trail)) {
        /* matching device: retain the component reference on the stack. */
        w.value = (s128 *)&self->start;
        w.axis = 3;
        self->start = (simd::Vector)func_0044BD80((s128 &)self->start, w.axis, 1.0f);
        func_00441F40(&pose);
        /* matching device: vf0 supplies both inputs of the zero vector. */
        register Vec origin asm("vf0");
        Vec zero = __builtin_mips5900_vsub(15, origin, origin, origin);
        Vec reverse = __builtin_mips5900_vsub(15, zero, self->direction, zero);
        func_0015E104(&pose, (s128)reverse, (s128)self->tip);
        func_0015DF6C(func_001652A8(self->trail), &pose);
    }
    self->caught = 0;
}
