#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

/* matching device: extract a vector lane with mtsab and qfsrv, then read its low word. */
inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Step;
struct Range { f32 nearest, farthest; };
struct Move { s32 id; f32 reach; };
struct Arena { u8 pad[0x70]; f32 limit; };

struct Actor {
    u8 pad0[0x260];
    Vec4 position;
    u8 pad270[0x20];
    Actor *opponent;
    u8 pad294[0xC];
    s32 state;
    s32 move;
    u8 pad2A8[0x18];
    Arena *arena;
    u8 pad2C4[0x2D31 - 0x2C4];
    bool active;
    u8 pad2D32[0xE];
    s32 result;
    s32 index;
    f32 delay, patience, reaction;
    Range *range;

    /* matching device: read the state through a call so the two tests stay separate compares. */
    s32 State() const { return state; }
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

static inline bool Outside(Vec4 &position, f32 limit)
{
    if (position[0] >= limit || position[0] <= -limit)
        return true;
    return false;
}

/* Runs one step of a computer-controlled fighter that keeps its distance: it walks towards or away from the
   opponent and ends the step on a chance to attack, at the arena edge or when its patience runs out. */
extern "C" void ApeFistComputer_moveToRange(Actor *self, Step *step)
{
    if (!self->active) {
        ApeFistChar_requestState(self, 1, -1);
        return;
    }
    switch (Task_getStep(step)) {
    case 0:
        if (!self->range) {
            self->result = 0;
            Task_popHandler(step);
            return;
        }
        Task_nextStep(step);
    case 1:
        self->delay -= game_pictureTime;
        if (self->delay < 0.0f) {
            Task_nextStep(step);
        } else {
            ApeFistChar_requestState(self, 1, -1);
            break;
        }
    case 2: {
        f32 distance = ApeFistChar_getOpponentDistance(self);
        if (distance < self->range->nearest) {
            if (self->range->nearest - distance > 4.0f || self->patience < 0.1f)
                ApeFistChar_requestState(self, 3, 1);
            else
                ApeFistChar_requestState(self, 2, 1);
        } else if (distance > self->range->farthest) {
            if (distance - self->range->farthest > 6.0f || self->patience < 0.1f)
                ApeFistChar_requestState(self, 3, 0);
            else
                ApeFistChar_requestState(self, 2, 0);
        } else {
            self->result = 0;
            Task_popHandler(step);
            return;
        }
        break;
    }
    }
    if (self->opponent && self->opponent->state == 6) {
        Move *move = D_00695040[self->opponent->move];
        if (ApeFistChar_getOpponentDistance(self) < move->reach) {
            self->reaction -= game_pictureTime;
            if (self->reaction < 0.0f) {
                self->result = 4;
                Task_popHandler(step);
                return;
            }
        }
    }
    Vec4 position = self->position;
    if ((self->State() == 3 || self->State() == 2) && Outside(position, self->arena->limit)) {
        self->result = 5;
        Task_popHandler(step);
        return;
    }
    self->patience -= game_pictureTime;
    if (self->patience < 0.0f) {
        self->result = 6;
        Task_popHandler(step);
    }
}
