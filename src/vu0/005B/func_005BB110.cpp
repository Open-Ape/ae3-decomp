#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the interpolation in the VU. */
/* The four source vectors and shared timer suggest two linear interpolations. */
typedef float Vec __attribute__((vector_size(16)));
struct Params { u8 pad[0x220]; f32 duration; };
struct Tween {
    u8 pad[4];
    Params *settings;
    bool active;
    Vec a, b;
    Vec startA, startB, endA, endB;
    f32 timer;
};
struct Sink { s32 (**vt)(Sink *, void *); };
struct Object {
    u8 pad[0xA0];
    Sink *sink;
    u8 padA4[0x19C];
    u8 data[0x30];
    f32 timer;
    u8 pad274[0x1F4];
    void *handle;
    Tween *tween;
};

extern "C" {
void func_0037A738(f32 *, f32);
void func_00378728(void *);
f32 func_0037A75C(f32 *, f32, f32);

void func_005BB110(Object *self)
{
    func_0037A738(&self->timer, 1.0f);
    func_00378728(self->handle);
    Tween *t = self->tween;
    if (t) {
        f32 duration = t->settings->duration;
        func_0037A738(&t->timer, 1.0f);
        func_0037A75C(&t->timer, 0.0f, duration);
        f32 u = t->timer / duration;
        f32 v = 1.0f - u;
        Vec a = __builtin_mips5900_vmulf(15, t->startA, v, t->startA);
        Vec c = __builtin_mips5900_vmulf(15, t->endA, u, t->endA);
        Vec b = __builtin_mips5900_vmulf(15, t->startB, v, t->startB);
        Vec d = __builtin_mips5900_vmulf(15, t->endB, u, t->endB);
        t->a = __builtin_mips5900_vadd(15, a, c, a);
        t->b = __builtin_mips5900_vadd(15, b, d, b);
        t->active = true;
    }
    if (self->sink)
        self->sink->vt[1](self->sink, self->data);
}
}
