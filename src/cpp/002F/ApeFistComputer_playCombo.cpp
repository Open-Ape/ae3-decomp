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
extern f32 game_pictureTime;
extern Move *D_00695040[];
s32 Task_getStep(Step *);
void Task_nextStep(Step *);
void Task_popHandler(Step *);
f32 ApeFistChar_getOpponentDistance(Actor *);
void ApeFistChar_requestState(Actor *, s32, s32);
}

/* Runs one step of a computer-controlled fighter that plays a list of moves, each with the distance it needs. */
extern "C" void ApeFistComputer_playCombo(Actor *self, Step *step)
{
    if (!self->active) {
        ApeFistChar_requestState(self, 1, -1);
        return;
    }
    switch (Task_getStep(step)) {
    case 0:
        if (!self->combo) {
            self->result = 0;
            Task_popHandler(step);
            return;
        }
        self->index = 0;
        Task_nextStep(step);
        break;
    case 1:
        self->delay -= game_pictureTime;
        if (!(self->delay < 0.0f))
            break;
        if (self->blocked)
            break;
        Task_nextStep(step);
    case 2: {
        s32 started = 0;
        if (!self->request) {
            self->counted = 0;
            /* matching device: add the table address to the scaled index, in that order. */
            Combo *combo = (Combo *)(self->index * 16 + (s32)self->combo);
            if (combo->request == -1) {
                self->result = 0;
                ApeFistChar_requestState(self, 1, -1);
                Task_nextStep(step);
                break;
            }
            ApeFistChar_requestState(self, combo->request, combo->value);
            started = 1;
            self->index++;
        }
        f32 distance = ApeFistChar_getOpponentDistance(self);
        s32 last;
        if (self->model->time / self->duration < 0.5f || started)
            last = self->index < 2 ? 0 : self->index - 2;
        else
            last = self->index - 1;
        if (self->state == 7) {
            self->result = 4;
            Task_popHandler(step);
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
                Task_popHandler(step);
                return;
            }
            if (distance > combo->farthest) {
                self->result = 2;
                Task_popHandler(step);
                return;
            }
        }
        break;
    }
    case 3: {
        f32 distance = ApeFistChar_getOpponentDistance(self);
        if (self->state == 1) {
            Task_popHandler(step);
            return;
        }
        if (self->state == 7) {
            self->result = 4;
            Task_popHandler(step);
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
            Task_popHandler(step);
            return;
        }
        if (distance > combo[-1].farthest) {
            self->result = 2;
            Task_popHandler(step);
            return;
        }
        break;
    }
    }
    f32 scale[5] = { 1.0f, 1.0f, 1.5f, 1.0f, 1.2f };
    if (self->opponent && self->opponent->state == 6) {
        f32 reach = D_00695040[self->opponent->move]->reach * scale[self->opponent->move];
        if (ApeFistChar_getOpponentDistance(self) < reach) {
            self->reaction -= game_pictureTime * 2.0f;
            if (self->reaction < 0.0f) {
                self->result = 4;
                Task_popHandler(step);
            }
        }
    }
}
