/* matching device: -mvu0-use-vf1-vf31 for motion and orientation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix { s128 row[4]; };
struct Component { s128 *value; s32 axis; };

/* Layout inferred from the four delayed positions and their visibility flags. */
struct Params {
    u8 pad[0x188];
    f32 distance, lifetime, bias;
};
struct Part {
    u8 pad[0x30];
    u8 visible;
};
struct Object {
    u8 pad[0x58];
    f32 duration, time;
    s128 position, previous, origin, field90, direction;
    f32 speed;
    u8 padB4[4];
    u8 active;
    u8 padB9[3];
    Params *params;
    u8 padC0[0x18];
    Part *parts[4];
    u8 padE8[8];
    s128 points[4];
    f32 weights[4];
    u16 transform[2];
};

extern "C" {
extern f32 D_00635488;
void func_0020AF68(Object *);
s32 func_001651E4(u16 *);
s128 func_0044BD80(s128, s32, f32);
void func_00441F40(Matrix *);
void func_0015E104(Matrix *, s128, s128);
void *func_001652A8(u16 *);
void func_0015DF6C(void *, const Matrix *);
f32 func_0036DA14(f32);
}

extern "C" void func_004FA270(Object *self)
{
    Component w;
    Matrix pose;
    self->time += D_00635488;
    f32 interval = self->duration * 0.25f;
    f32 distance = self->speed * self->time;
    distance = distance <? self->params->distance;
    Vec d = (Vec)self->direction;
    Vec p = (Vec)self->origin;
    Vec step = __builtin_mips5900_vmulf(15, d, distance, d);
    self->position = (s128)__builtin_mips5900_vadd(15, p, step, p);
    bool any = false;
    for (s32 i = 0; i < 4; i++) {
        f32 t = self->time - interval * i;
        self->parts[i]->visible = 1;
        if (t < 0.0f || t > self->params->lifetime || t * self->speed > self->params->distance) {
            self->parts[i]->visible = 0;
        } else {
            any = true;
            f32 phase = 6.0f;
            Vec d = (Vec)self->direction;
            Vec p = (Vec)self->origin;
            Vec offset = __builtin_mips5900_vmulf(15, d, t * self->speed, d);
            /* matching device: keep the origin and offset live through the frequency load. */
            asm("" : "+f"(phase) : "j"(p), "j"(offset));
            self->points[i] = (s128)__builtin_mips5900_vadd(15, p, offset, p);
            self->weights[i] = 0.7f;
            self->weights[i] *= func_0036DA14(t * phase);
            self->weights[i] *= func_0036DA14(t * 8.4f);
            self->weights[i] += self->params->bias;
            self->weights[i] *= func_0036DA14(t * 1.57079637f);
        }
    }
    if (!any)
        func_0020AF68(self);
    if (func_001651E4(self->transform)) {
        /* matching device: retain the component reference on the stack. */
        w.value = &self->origin;
        w.axis = 3;
        self->origin = func_0044BD80(self->origin, w.axis, 1.0f);
        func_00441F40(&pose);
        /* matching device: vf0 supplies both inputs of the zero vector. */
        register Vec origin asm("vf0");
        Vec zero = __builtin_mips5900_vsub(15, origin, origin, origin);
        Vec reverse = __builtin_mips5900_vsub(15, zero, (Vec)self->direction, zero);
        func_0015E104(&pose, (s128)reverse, self->position);
        func_0015DF6C(func_001652A8(self->transform), &pose);
    }
    self->active = 0;
}
