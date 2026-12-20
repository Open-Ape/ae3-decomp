#include "common.h"

namespace {
/* Layout inferred from the state queries and virtual call offsets. */
struct Event;
struct State;
struct StateOps {
    u8 pad[8];
    s32 (*kind)(State *);
    u8 padC[0xC];
    s32 (*step)(State *, Event *, s32);
};
struct State { StateOps *ops; };
struct Event {
    s32 value;
    State *state;
};
struct Part;
struct Handler;
struct Methods {
    u8 pad[0x2C];
    s32 (*tick)(Handler *, Part *);
    u8 pad30[0xC];
    s32 (*run)(Handler *, Part *);
    s32 (*update)(Handler *, Part *);
};
struct Handler { Methods *ops; };
struct Part {
    Handler *handler;
    State *state;
    void update() { handler->ops->update(handler, this); }
};
struct Model { u8 pad[0x40]; s128 position; };

struct Item { s128 data[11]; };
struct Mode { u8 pad[8]; s32 id; };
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
    u8 pad[0x38];
    Model *model;
    u8 pad3C[0x3B0 - 0x3C];
    u8 motion[0x104];
    Part part4B4;
    u8 pad4BC[0x38];
    Part part4F4;
    u8 pad4FC[0xA0];
    Part part59C;
    u8 pad5A4[0xDC];
    Part part680;
    u8 pad688[0x28];
    Part part6B0;
    u8 pad6B8[0x24];
    Part part6DC;
    u8 pad6E4[0x24];
    Part part708;
    u8 pad710[0xC];
    Part part71C;
    u8 pad724[0x9C];
    bool enabled, active;
    u8 pad7C2[0x12];
    f32 angleX, targetX, angleY, targetY;
    u8 pad7E4[0xDC];
    u8 data[0x50];
    Component component;
    Animation first;
    Animation second;
    u8 padA90[0x40];
    Part partAD0;
    u8 padAD8[0x308];
    Item items[16];
    Item pair[2];
    u8 end[0x48], sub[0x18], tail[4];
};
}

extern "C" {
extern f32 D_00635488;
extern Mode D_0063F430;
s128 func_00186FBC(void *, s128 *, s32);
void func_00276234(void *, s128 *);
void func_002782E0(Model *);
void func_0017D92C(Component *);
void func_0017D074(Animation *);
f32 func_001880EC(f32, f32, f32);
void func_001AC85C(Item *);
void func_001AC39C(Item *);
s32 func_00319574(Mode *);
void func_001ACCE4(void *);
void func_001AD16C(void *, void *);
void func_001ACC0C(void *);

s32 func_001ABC98(Actor *self, Event *event)
{
    if (!self->active)
        return 0;

    event->state->ops->step(event->state, event, event->value);
    self->part680.update();
    self->part4B4.update();
    self->part4F4.update();
    self->part59C.update();
    self->part6B0.update();
    self->part708.update();
    Part &part = self->part71C;
    part.handler->ops->tick(part.handler, &part);
    s128 pos = self->model->position;
    s128 result = func_00186FBC(self->motion, &pos, 1);
    func_00276234(self->model, &result);
    self->part6DC.update();
    func_002782E0(self->model);
    func_0017D92C(&self->component);
    self->first.input = self->component.value;
    func_0017D074(&self->first);
    func_0017D074(&self->second);
    self->angleX = func_001880EC(self->angleX, self->targetX, D_00635488 * 0.5f);
    self->angleY = func_001880EC(self->angleY, self->targetY, D_00635488 * 0.5f);
    for (s32 i = 0; i < 2; ++i)
        func_001AC85C(&self->pair[i]);
    for (s32 i = 0; i < 16; ++i)
        func_001AC39C(&self->items[i]);
    if (self->enabled) {
        Part &extra = self->partAD0;
        extra.handler->ops->run(extra.handler, &extra);
    }
    /* matching device: test the mode with xori before the branch. */
    if ((D_0063F430.id ^ 3) == 0)
        func_00319574(&D_0063F430);
    func_001ACCE4(self->sub);
    func_001AD16C(self->tail, self->data);
    func_001ACC0C(self->end);
    return 0;
}
}
