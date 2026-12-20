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
    s32 kind() { return state->ops->kind(state); }
};
struct Part;
struct Handler;
struct Methods {
    u8 pad[0x2C];
    s32 (*tick)(Handler *, Part *);
    u8 pad30[0xC];
    s32 (*run)(Handler *, Part *);
    s32 (*update)(Handler *, Part *);
    u8 pad44[0x20];
    s32 (*finish)(Handler *, Part *);
};
struct Handler { Methods *ops; };
struct Part {
    Handler *handler;
    State *state;
    u8 pad[4];
    void update() { handler->ops->update(handler, this); }
};
struct Model { u8 pad[0x40]; s128 position; };

/* matching device: -mvu0-use-vf1-vf31 enables the local-space transform. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct Matrix { s128 x, y, z, pos; };
struct Params { u8 pad[0x20]; f32 rate; };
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
/* The probe uses both endpoints and rewrites the hit mask at +0x28. */
struct Probe {
    s128 start, end;
    u8 pad20[8];
    s32 flags;
    u8 pad2C[0x14];
};
struct Actor {
    u8 pad[0x1C];
    Params *params;
    u8 pad20[8];
    Model *model;
    u8 pad2C[0x334];
    u8 motion[0xF4];
    Part part454;
    u8 pad460[0x84];
    Part part4E4;
    u8 pad4F0[0x40];
    Part part530;
    u8 pad53C[0x24];
    Part part560;
    u8 pad56C[0xE4];
    Part part650;
    u8 pad65C[0x14];
    void *target;
    u8 pad674[0xC];
    Probe probe;
    u8 pad6C0[0xC];
    s32 mode;
    u8 pad6D0[8];
    f32 timer;
    u8 pad6DC[8];
    f32 delay;
    u8 pad6E8[0x88];
    Component components[2];
    Animation first;
    Animation second;
    u8 pad9C0[0x530];
    Part action;
    u8 padEFC[0xC4];
    Part extra[2];
    u8 tail[4];
};
}

extern "C" {
extern f32 D_00635488;
s128 func_00235940(void *, s128);
void func_00184680(Probe *);
s128 func_00186FBC(void *, s128 *, s32);
void func_00276234(void *, s128 *);
void func_001B35A4(Model *);
void func_002782E0(Model *);
void func_0017D92C(Component *);
void func_0017D074(Animation *);
Matrix *func_00275FF8(Model *);
void func_00441F40(Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
void func_00182FC8(Part *, s32);
void func_001BA1A4(void *);
}

static inline f32 LocalZ(const Matrix &m, Vec point)
{
    /* matching device: vf0.w supplies the one for the translation row. */
    register Vec unit asm("vf0");
    Vec acc = __builtin_mips5900_vmulbc(15, (Vec)m.x, point, 1, point);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.y, point, 2, point);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.z, point, 4, point);
    Vec v = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.pos, unit, 8, point);
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0);
    /* matching device: extract the low word of the upper half as a float. */
    f32 z;
    asm("sll %0,%1,0" : "=r"(z) : "r"(zw));
    return z;
}

extern "C" s32 func_001B80DC(Actor *self, Event *event)
{
    Matrix local, temp;
    s128 pos, result;
    event->state->ops->step(event->state, event, event->value);
    self->part530.update();
    Part *p = &self->part4E4;
    p->update();
    if (p->state->ops->kind(self->part4E4.state) == 2)
        self->part454.update();
    self->part560.update();
    Probe *probe = &self->probe;
    probe->start = self->model->position;
    self->probe.end = func_00235940(self->target, self->model->position);
    func_00184680(probe);
    Part &part = self->part650;
    part.handler->ops->tick(part.handler, &part);
    pos = self->model->position;
    result = func_00186FBC(self->motion, &pos, 1);
    func_00276234(self->model, &result);
    self->timer -= self->params->rate * D_00635488;
    if (self->timer < 0.0f)
        self->timer = 0.0f;
    func_001B35A4(self->model);
    func_002782E0(self->model);
    for (s32 i = 0; i < 2; ++i)
        func_0017D92C(&self->components[i]);
    self->first.input = self->components[0].value;
    func_0017D074(&self->first);
    if (self->mode == 1)
        func_0017D074(&self->second);

    if (event->kind() != 6 && event->kind() != 5) {
        if (self->probe.flags & 3) {
            Matrix *base = func_00275FF8(self->model);
            func_00441F40(&temp);
            local = *func_00359F44(&temp, base);
            Vec point = (Vec)func_00235940(self->target, self->model->position);
            if (LocalZ(local, point) < 0.0f) {
                if (self->delay == 0.0f)
                    func_00182FC8(&self->action, 1);
                self->delay = 2.0f;
            }
        }
        if (self->delay != 0.0f) {
            self->delay -= D_00635488;
            if (self->delay < 0.0f) {
                self->delay = 0.0f;
                func_00182FC8(&self->action, 4);
            }
        }
    }
    Part &action = self->action;
    action.handler->ops->finish(action.handler, &action);
    for (s32 i = 0; i < 2; ++i) {
        Part &extra = self->extra[i];
        extra.handler->ops->run(extra.handler, &extra);
    }
    func_001BA1A4(self->tail);
    return 0;
}
