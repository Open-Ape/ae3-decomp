#include "common.h"

struct Step;
struct Combo { f32 nearest, farthest; s32 request, value; };
struct Move { s32 id; f32 reach; };
struct Model { u8 pad[0x100]; f32 time; };

struct Actor {
    u8 pad0[0x250];
    Model *model;
    f32 duration;
    u8 pad258[0x38];
    Actor *opponent;
    u8 pad294[0xC];
    s32 state;
    s32 move;
    s32 request, next, blocked;
    u8 pad2B4[0x2D31 - 0x2B4];
    bool active;
    u8 pad2D32[0xE];
    s32 result;
    s32 index;
    f32 delay, patience, reaction;
    Combo *combo;
    u8 pad2D58[0x10];
    s32 counted, count;
};

extern "C" {
extern f32 D_00635488;
extern Move *D_00695040[];
s32 func_0025B1E0(Step *);
void func_0025B2AC(Step *);
void func_0025B320(Step *);
f32 func_002EB8F0(Actor *);
void func_002ED4DC(Actor *, s32, s32);
}

/* Runs one step of a computer-controlled fighter that plays a list of moves, each with the distance it needs. */
extern "C" void func_002F2258(Actor *self, Step *step)
{
    if (!self->active) {
        func_002ED4DC(self, 1, -1);
        return;
    }
    switch (func_0025B1E0(step)) {
    case 0:
        if (!self->combo) {
            self->result = 0;
            func_0025B320(step);
            return;
        }
        self->index = 0;
        func_0025B2AC(step);
        break;
    case 1:
        self->delay -= D_00635488;
        if (!(self->delay < 0.0f))
            break;
        if (self->blocked)
            break;
        func_0025B2AC(step);
    case 2: {
        s32 started = 0;
        if (!self->request) {
            self->counted = 0;
            /* matching device: add the table address to the scaled index, in that order. */
            Combo *combo = (Combo *)(self->index * 16 + (s32)self->combo);
            if (combo->request == -1) {
                self->result = 0;
                func_002ED4DC(self, 1, -1);
                func_0025B2AC(step);
                break;
            }
            func_002ED4DC(self, combo->request, combo->value);
            started = 1;
            self->index++;
        }
        f32 distance = func_002EB8F0(self);
        s32 last;
        if (self->model->time / self->duration < 0.5f || started)
            last = self->index < 2 ? 0 : self->index - 2;
        else
            last = self->index - 1;
        if (self->state == 7) {
            self->result = 4;
            func_0025B320(step);
            return;
        }
        if (self->opponent && self->opponent->blocked) {
            if (!self->counted) {
                self->counted = 1;
                self->count++;
            }
            break;
        }
        if (last) {
            /* matching device: same order of the address sum. */
            Combo *combo = (Combo *)(last * 16 + (s32)self->combo);
            if (distance < combo->nearest) {
                self->result = 1;
                func_0025B320(step);
                return;
            }
            if (distance > combo->farthest) {
                self->result = 2;
                func_0025B320(step);
                return;
            }
        }
        break;
    }
    case 3: {
        f32 distance = func_002EB8F0(self);
        if (self->state == 1) {
            func_0025B320(step);
            return;
        }
        if (self->state == 7) {
            self->result = 4;
            func_0025B320(step);
            return;
        }
        if (self->opponent && self->opponent->blocked) {
            if (!self->counted) {
                self->counted = 1;
                self->count++;
            }
            break;
        }
        Combo *combo = &self->combo[self->index];
        if (distance < combo[-1].nearest) {
            self->result = 1;
            func_0025B320(step);
            return;
        }
        if (distance > combo[-1].farthest) {
            self->result = 2;
            func_0025B320(step);
            return;
        }
        break;
    }
    }
    f32 scale[5] = { 1.0f, 1.0f, 1.5f, 1.0f, 1.2f };
    if (self->opponent && self->opponent->state == 6) {
        f32 reach = D_00695040[self->opponent->move]->reach * scale[self->opponent->move];
        if (func_002EB8F0(self) < reach) {
            self->reaction -= D_00635488 * 2.0f;
            if (self->reaction < 0.0f) {
                self->result = 4;
                func_0025B320(step);
            }
        }
    }
}
