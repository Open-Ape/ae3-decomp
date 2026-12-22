#include "common.h"

/* Inferred from the shared timer tests, paired animation calls and matrix lookup. */
struct Model { u8 pad[0x114]; f32 rate; };
struct Matrix { s128 row[4]; };
struct Object {
#ifndef VERSION_SCPS_15096
    u8 pad[0x10];
#endif
    u8 state[0x58];
    s32 current;
    u8 gap[4];
    s32 step;
    u8 gap74[8];
    f32 timer;
    u8 gap80[8];
    u8 disabled;
    u8 gap89[0x67];
    Model *a;
#ifdef VERSION_SCPS_15096
    u8 gapF4[0xFC];
#else
    u8 gapF4[0x11C];
#endif
    Model *b;
    u8 gap214[0xA5C];
    u8 effect[0xC50], second[0x420], part[0x480];
    s32 next;
};

extern "C" {
extern const char *D_0062FED8, *D_0062FED0, *D_0062FED4, *D_0062FEDC;
extern const char D_006B9380[];
s32 func_004496A8(Object *);
void func_0044809C(Object *);
void func_00448BD0(Object *);
void func_00104470(void *, s32);
void func_001043E8(void *, s32, u8);
void func_0010EFE0(Model *, const char *);
void func_00277118(Model *, s32, f32);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);
Matrix func_0010F56C(Model *, const char *);
void func_0010D080(void *, s128);
void func_0010CD14(void *);

/* matching device: -fno-optimize-sibling-calls keeps the update before the common return. */
void func_00446F18(Object *p)
{
    const char *names[4] = {D_0062FED8, D_0062FED0, D_0062FED4, D_0062FEDC};
    const char *name = names[func_004496A8(p)];
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case -1:
        break;
    case 0:
        func_00104470(p->state, 1);
        p->a->rate = 0.25f;
        p->b->rate = 0.25f;
        func_0010EFE0(p->a, name);
        func_0010EFE0(p->b, name);
        func_00277118(p->a, 0, 2.0f);
        func_00277118(p->b, 0, 2.0f);
        p->a->rate = 0.083333f;
        p->b->rate = 0.083333f;
        func_0010A744(p->part, 1);
        func_0010A73C(p->part, 1);
        p->timer = 0.3f;
        break;
    case 1:
        func_00448BD0(p);
        func_00104470(p->state, 1);
        func_00277118(p->a, 0, 1.0f);
        func_00277118(p->b, 0, 1.0f);
        p->timer = 1.0f;
        break;
    case 2: {
        func_0010D080(p->effect, func_0010F56C(p->b, D_006B9380).row[3]);
        func_0010CD14(p->effect);
        func_0010CD14(p->second);
        s32 current = p->current;
        s32 next = p->next;
        if (next == current) {
            func_001043E8(p->state, 3, 1);
            return;
        }
        func_001043E8(p->state, next, 1);
        break;
    }
    }
    func_0044809C(p);
}
}
