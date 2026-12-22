#include "common.h"

namespace {

/* Fields inferred from the motion accessors and the angle update. */
typedef float Vec __attribute__((vector_size(16)));
struct Model { u8 pad[0x10]; s32 mode; };
struct Actor {
    u8 pad[4];
    Model *model;
    u8 pad08[0xF0 - 8];
    f32 x, y;
    u8 padF8[8];
    f32 value, value104, value108;
    u8 pad10C[0x200 - 0x10C];
    f32 f200, f204;
    u128 v210, v220, v230;
    f32 f240, f244, f248, f24C, f250, f254;
    u8 pad258[0x40C - 0x258];
    void *list;
};
struct Settings {
    u8 pad[0x24];
    f32 angle;
    u8 pad28[0x20];
    f32 scale, first, last, middleScale, trigger;
    u8 pad5C[4];
    f32 restart;
};
struct State {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC];
    Settings settings;
    u8 pad94[0x180 - 0x94];
    s32 action;
};
struct Motion { u8 pad[0x30]; f32 time, scale; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };

}

extern "C" {
u128 func_0047DACC(u128, f32);
f32 func_0044C3A8(Vec);
Handle *func_00344D90(Actor *);
f32 func_00344DC4(Actor *);
void func_0034F2A0(State *);
s32 func_003500B4(State *);
void func_0034C02C(void *, s32, s32);
extern f32 D_00697000, D_00697004, D_0069700C;

static inline f32 integral(f32 value)
{
    /* matching device: keep the integer conversion in the FPU. */
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(value) : "f"(value));
    return value;
}

s32 func_0059D8D8(State *self)
{
    f32 zero = 0.0f;
    Actor *actor = self->actor;
    u128 reset = func_0047DACC(0, zero);
    actor->v210 = reset;
    actor->v230 = reset;
    actor->v220 = reset;
    actor->f204 = zero;
    actor->f200 = zero;
    u128 bits = 0;
    /* matching device: pass the zero vector through a general register. */
    __asm__("" : "+r"(bits));
    f32 height = func_0044C3A8((Vec)bits);
    /* matching device: the state paths join in t5 before the return. */
    register s32 result asm("t5") = 3;
    actor->f24C = height;
    actor->f254 = height;
    actor->f244 = zero;
    actor->f250 = height;
    actor->f240 = zero;

    if (actor->model->mode == 2) {
        /* matching device: keep the settings base in s2 across the motion calls. */
        register Settings *settings asm("s2") = &self->settings;
        f32 frame = func_00344DC4(actor);
        f32 scale;
        if (self->settings.first <= frame && frame <= self->settings.last)
            scale = self->settings.middleScale;
        else
            scale = 1.0f;
        if (settings->last < frame) {
            scale = settings->scale * 1.25f;
        }
        func_00344D90(actor)->node->motion->scale = scale;
        func_0034F2A0(self);

        f32 value = actor->value;
        actor->y = 0.0f;
        actor->value108 = value;
        actor->value104 = value;
        actor->x = 0.0f;
        f32 angle = settings->angle + 0.017453291f;
        f32 reference = actor->y;
        /* matching device: form the output pointer after reading the original angle. */
        __asm__("" : "+r"(settings) : "f"(angle));
        f32 *out = &settings->angle;
        if (angle < reference) {
            f32 t = angle - 3.1415927f;
            angle = (t - integral(t / 6.2831855f) * 6.2831855f) + 3.1415927f;
        } else {
            f32 t = angle + 3.1415927f;
            angle = (t - integral(t / 6.2831855f) * 6.2831855f) - 3.1415927f;
        }
        f32 trigger = settings->trigger;
        *out = angle;
        if (trigger <= frame) {
            if (!func_003500B4(self) && self->action != 3) {
                Motion *motion = func_00344D90(actor)->node->motion;
#ifdef VERSION_SCPS_15096
                motion->time = self->settings.restart * D_00697000 / D_0069700C;
#else
                motion->time = self->settings.restart * D_00697004;
#endif
                result = 2;
            } else {
                func_0034C02C(actor->list, 1, 0);
                result = 1;
            }
        } else {
            result = 0;
        }
    }
    return result;
}
}
