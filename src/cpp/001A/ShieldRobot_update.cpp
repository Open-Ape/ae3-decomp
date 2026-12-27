#include "common.h"

namespace {
/* Layout inferred from the state queries and virtual call offsets. */
struct Event;
struct State;
struct StateOps {
    u8 pad[8];
    s32 (*kind)(State *);
    u8 padC[0x10];
    s32 (*advance)(State *, Event *, s32);
};
struct State { StateOps *ops; };
struct Event {
    s32 value;
    State *state;
    s32 kind() { return state->ops->kind(state); }
};
struct Part;
struct Handler;
struct Methods {
    u8 pad[0x40];
    s32 (*update)(Handler *, Part *);
    u8 pad44[0xC];
    s32 (*finish)(Handler *, Part *);
};
struct Handler { Methods *ops; };
struct Part {
    Handler *handler;
    State *state;
    void update() { handler->ops->update(handler, this); }
};
struct Model { u8 pad[0x40]; s128 position; };

/* The component stride is 0xD0. Its output feeds the first palette animation. */
struct Animation {
    u8 pad[0x50];
    f32 input;
    u8 pad54[4];
};
struct Component {
    u8 pad[0xAC];
    f32 value;
    u8 padB0[0x20];
};
struct Actor {
    u8 pad[0x10];
    Model *model;
    u8 pad14[0x34C];
    u8 motion[0x104];
    Part part464;
    u8 pad46C[0xD4];
    Part part540;
    u8 pad548[0x28];
    Part part570;
    u8 pad578[0x64];
    Part part5DC;
    u8 pad5E4[0x44];
    Part part628;
    u8 pad630[0x10];
    Part part640;
    u8 pad648[0x7C];
    f32 timer;
    u8 pad6C8[8];
    f32 angle;
    u8 pad6D4[8];
    f32 offset;
    u8 pad6E0[4];
    f32 target;
    u8 pad6E8[0xC8];
    Component component;
    Animation first;
    u8 pad8D8[8];
    Part part8E0;
};
}

extern "C" {
extern f32 game_pictureTime;
s128 NavMover_move(void *, s128 *, s32);
void Puppet_setPosition(void *, s128 *);
void shieldRobot_putOnGround(Model *);
void Puppet_update(Model *);
void Zenmai_update(Component *);
void ClutAnimation_update(Animation *);
}

/* matching device: schedule the absolute difference separately from the step. */
static inline f32 Abs(f32 f)
{
    f32 out;
    asm("abs.s %0,%1" : "=f"(out) : "f"(f));
    return out;
}

/* Advances navigation, actions, puppet, winding key, palette and shield each frame, steering toward the target angle
 * when both Turn and Shoot are idle. */
extern "C" s32 ShieldRobot_update(Actor *self, Event *event)
{
    event->state->ops->advance(event->state, event, event->value);
    self->part540.update();
    self->part5DC.update();
    self->part464.update();
    self->part570.update();
    s128 pos = self->model->position;
    s128 result = NavMover_move(self->motion, &pos, 1);
    Puppet_setPosition(self->model, &result);
    if (self->timer < 0.0f)
        self->timer = 0.0f;
    Part *p640 = &self->part640;
    p640->update();
    Part *p628 = &self->part628;
    p628->update();
    if (p628->state->ops->kind(self->part628.state) == 2 &&
        p640->state->ops->kind(self->part640.state) == 2) {
        f32 angle = self->angle;
        f32 target = self->target;
        if (angle != target) {
            f32 step = game_pictureTime * 8.0f;
            f32 adjusted = target;
            if (Abs(angle - target) > 3.1415927f)
                adjusted += adjusted < 0.0f ? 6.2831855f : -6.2831855f;
            if (angle < adjusted) {
                self->angle = adjusted <? (angle + step);
                if (self->angle > 3.1415927f)
                    self->angle -= 6.2831855f;
            } else {
                self->angle = adjusted >? (angle - step);
                if (self->angle < -3.1415927f)
                    self->angle += 6.2831855f;
            }
        }
        f32 *out = &self->offset;
        *out = event->kind() == 7 ? -self->angle : 0.0f;
    }
    shieldRobot_putOnGround(self->model);
    Puppet_update(self->model);
    Zenmai_update(&self->component);
    self->first.input = self->component.value;
    ClutAnimation_update(&self->first);
    Part &part = self->part8E0;
    part.handler->ops->finish(part.handler, &part);
    return 0;
}
