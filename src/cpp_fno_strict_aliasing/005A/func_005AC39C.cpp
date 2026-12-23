/* matching device: -fno-strict-aliasing preserves the launch record store order. */
#include "common.h"

namespace {
/* Layout inferred from the launch records, state pair and flag writes. */
struct Arc { f32 distance, limit; s32 type; f32 speed, height; };
struct Aim { s128 position, direction; s32 type; f32 range, angle, speed; };
struct State { void (*handler)(); s32 adjustment; };
struct Info { u8 pad[0x10]; s32 kind; };
struct Counter { u8 pad[8]; s32 count; };
struct Actor {
    u8 pad[4];
    Info *info;
    u8 gap[0xE0 - 8];
    s128 facing;
    u8 gapF0[0x3D0 - 0xF0];
    u8 sound[0x3C];
    Counter *counter;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    State next;
    s64 serial;
    f32 range;
    bool arc, aim, active;
};
struct Settings { u8 pad[0x3C]; f32 height; };
struct Game { u8 pad[0xF0]; Settings *settings; };
}

extern "C" {
f32 func_003317FC(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
void func_0033E2AC(Actor *, s32);
void func_00348C24(void *, s32);
s32 func_00350988();
void *func_00333AF4(s32, s32);
s32 func_00336254(s32, s32, s32, s32, s32, s32, s32);
void func_00351324(Action *, s32);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
s32 func_00351218(Action *);
extern s64 D_006A2F28;
extern Game *D_00697CF4;
extern f32 D_00635484;
extern const char D_00710C38[];
extern const State D_00710D58;

s32 func_005AC39C(Action *self)
{
    Actor *actor = self->actor;
    func_003452F8(actor, actor->facing, func_003317FC, 15.0f, 0.45f);
    self->range = 100.0f;
    func_0033E2AC(actor, 7);
    s64 id = D_006A2F28++;
    self->serial = id;
    func_00348C24(actor->sound, 2);
    if (!func_00350988()) {
        s32 kind = actor->info->kind;
        if (kind == 1) {
            Arc arc;
            f32 height = D_00697CF4->settings->height;
            arc.type = -1;
            arc.distance = 24.0f;
            arc.limit = 30.0f;
            arc.speed = 5.0f;
            arc.height = height;
            func_00351324(self, (s32)func_00333AF4((s32)actor, (s32)&arc));
            self->arc = true;
        } else if (kind == 2) {
            Aim aim;
            s128 direction = actor->facing;
            aim.position = 0;
            aim.direction = direction;
            aim.type = 8;
            aim.range = 22.0f;
            aim.angle = 0.78539807f;
            aim.speed = 15.0f;
            s32 frames = (s32)(D_00635484 * 10.499998f * 0.016666666f);
            func_00351324(self, func_00336254((s32)actor, (s32)&aim, 1, 16, frames, 0, 4));
            Counter *counter = actor->counter;
            self->aim = true;
            self->active = counter->count > 0;
        }
    }
    func_003497A8(actor->sound, 4);
    func_00349B50(actor->sound, D_00710C38);
    void (*handler)() = D_00710D58.handler;
    s32 adjustment = D_00710D58.adjustment;
    self->next.handler = handler;
    self->next.adjustment = adjustment;
    return func_00351218(self);
}
}
