#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
/* The controller starts at 0x10 in the US and PAL builds and at zero in Japan. */
struct Object {
#ifdef VERSION_SCPS_15096
    u8 controller[0x60];
#else
    u8 pad[0x10], controller[0x60];
#endif
    s32 step;
    u8 gap74[8];
    f32 timer, rate;
    const char *name;
    u8 disabled, gap89[2], active;
    f32 scale;
    u8 gap90[0x60];
    void *model;
    u8 gapF4[12];
    Vec pos, forward;
#ifdef VERSION_SCPS_15096
    u8 gap120[0xD0];
#else
    u8 gap120[0xF0];
#endif
    void *a, *b;
    u8 gap218[0xB38];
    u8 effect[0xE0], other[0x910];
    u8 c[0x80], d[0x280], e[0x80], f[0x104];
    f32 height, time, end, velocity;
    u8 gap1BD4[4];
    f32 alpha, duration, target, delta;
    u8 gap1BE8[0xF8];
    u8 part[0x84];
    f32 size;
    u8 gap1D68[0x3D8];
    f32 width, depth;
    u8 gap2148[0x3C];
    s32 count;
    f32 speed;
    u8 gap218C[4], enabled;
};
extern "C" {
extern const char D_006B8590[];
void func_001043E8(void *, s32, s32);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
void func_00104470(void *, s32);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);

/* matching device: -mvu0-use-vf1-vf31 for the offset and -fno-optimize-sibling-calls for the shared exit. */
void func_004474C8(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0: {
        /* The controller pointer is taken before the model calls. */
        void *controller = p->controller;
        p->active = 0;
        p->depth = 0.0f;
        p->width = 0.0f;
        func_0010EFE0(p->model, D_006B8590);
        func_0010EFE0(p->a, D_006B8590);
        func_0010EFE0(p->b, D_006B8590);
        func_00104470(controller, 1);
        p->name = 0;
        p->disabled = 1;
        func_0010CD9C(p->c);
        func_0010CD9C(p->d);
        func_0010CD14(p->e);
        func_0010CD14(p->effect);
        func_0010A744(p->part, 0);
        func_0010A73C(p->part, 0);
        break;
    }
    case 1: {
        p->enabled = p->active = step;
        p->depth = p->size;
        p->count = 0;
        /* A variable, not a literal: the division by it is kept and it stays in f20 across the calls. */
        f32 time = 0.5f;
        p->scale = time;
        p->width = p->size * 1.6f;
        p->rate = 0.1f;
        p->speed = 10.0f;
        func_001043E8(p->controller, 7, 1);
        func_0010CD9C(p->effect);
        p->end = 0.0f;
        p->time = time;
        p->velocity = -p->height / time;
        p->duration = p->target = 1.0f;
        p->delta = 1.0f - p->alpha;
        Vec offset = __builtin_mips5900_vmulf(15, p->forward, 5.0f, p->forward);
        Vec pos = __builtin_mips5900_vsub(15, p->pos, offset, p->pos);
        func_0010D080(p->other, (s128)pos);
        func_0010CD14(p->other);
        func_0010CD14(p->f);
        break;
    }
    }
}
}
