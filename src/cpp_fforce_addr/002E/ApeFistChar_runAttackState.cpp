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

/* matching device: -fforce-addr for the floating-point constants. */
struct Name { u128 lo, hi; };
/* matching device: the nontrivial copy passes the result through a hidden pointer. */
struct Handle {
    s16 id, generation;
    Handle() {}
    Handle(const Handle &h) : id(h.id), generation(h.generation) {}
};
struct Model {
    u8 pad0[0x100];
    f32 time;
};
struct Arena {
    u8 pad0[0x70];
    f32 limit;
};
struct Move {
    u8 pad0[0x90];
    f32 cancel, recover, start, end, range;
    u8 padA4[0x1C];
};
struct Stats {
    f32 base, power[5], multiplier;
};
struct Actor {
    u8 pad0[0x238];
    s32 sound;
    f32 facing, health, defense, guard, speed;
    Model *model;
    f32 duration;
    u8 pad258[8];
    Vec4 position;
    u8 pad270[0x20];
    Actor *other;
    u8 pad294[8];
    f32 rate;
    s32 state, index, request, next, blocked, active, last;
    Stats *stats;
    Arena *arena;
    u8 pad2C4[0x2D14 - 0x2C4];
    f32 recoil, direction, recovery;
    u8 pad2D20[0x10];
    u8 soundEnabled, damageEnabled;
    u8 pad2D32[2];
    s32 triggered;
};

extern "C" {
extern Move D_00694470[];
extern const char D_00701C40[], D_00701C50[], D_00701CC0[], D_00701CC8[];
s32 Task_getStep(void *);
void Task_nextStep(void *);
void Task_pushStep(void *, s32, s32);
void Task_popStep(void *);
void ApeFistChar_startMotionOnce(Actor *, Move *);
void ApeFistChar_changeState(Actor *, s32, void *);
void ApeFistChar_forceState(Actor *, s32);
s32 ApeFistChar_playSound(Actor *, s32);
void ApeFistChar_move(Actor *);
void ApeFistChar_updateModel(Actor *);
f32 ApeFistChar_getOpponentDistance(Actor *);
Handle ApeFistChar_showEffect(Actor *, s32);
void Octaword_fromText(Name *, const char *);
void vibration_play(s32, Name *, f32, f32);
}

static inline f32 progress(Actor *self)
{
    return self->model->time / self->duration;
}

static inline f32 damage(Actor *self)
{
    return self->other->stats->multiplier * self->stats->power[self->index] / self->defense;
}

/* State 6: carries out one of five attacks, tests the distance during the hitting part, takes health or guard from the
 * opponent and stops both for a moment after a hit. */
extern "C" void ApeFistChar_runAttackState(Actor *self, void *step)
{
    switch (Task_getStep(step)) {
    case 0: {
        s32 starts[] = {1, 2, 2, 2, 2};
        self->active = -2;
        self->triggered = 0;
        ApeFistChar_playSound(self, starts[self->index]);
        ApeFistChar_startMotionOnce(self, &D_00694470[self->index]);
        if (self->soundEnabled) {
            Name name;
            Octaword_fromText(&name, D_00701CC0);
            vibration_play(self->sound, &name, 1.0f, 1.0f);
        }
        Task_nextStep(step);
        break;
    }
    case 1:
        if ((D_00694470 + self->index)->start < progress(self)) {
            if (!self->triggered) {
                s32 attacks[] = {11, 12, 13, 14, 15};
                ApeFistChar_playSound(self, attacks[self->index]);
                self->triggered = 1;
            }
            if (progress(self) < (D_00694470 + self->index)->end) {
                self->active = self->index;
                if (ApeFistChar_getOpponentDistance(self) <= D_00694470[self->index].range && self->other->health != 0.0f) {
                    if (self->other->state != 4) {
                        if (self->damageEnabled) {
                            f32 amount;
                            if (self->other->state == 6 && self->other->index > 0)
                                amount = damage(self) * 1.5f;
                            else if (self->other->state == 5)
                                amount = damage(self) * 0.5f;
                            else
                                amount = damage(self);

                            Actor *other = self->other;
                            /* Truncate damage and the remaining health separately, in hundredths. */
                            amount *= 100.0f;
                            amount = (s32)amount;
                            f32 health = (s32)(other->health * 100.0f - amount) * 0.01f;
                            f32 value = health;
                            if (health < 0.0f)
                                value = 0.0f;
                            other->health = value;
                            if (health <= 0.0f) {
                                self->last = self->index;
                                ApeFistChar_showEffect(other, 5);
                            } else {
                                ApeFistChar_showEffect(self, 1);
                            }
                        }
                        self->other->next = self->index;
                        ApeFistChar_forceState(self->other, 7);
                        s32 reactions[] = {7, 8, 9, 10, 10};
                        ApeFistChar_playSound(self->other, reactions[self->index]);
                        if (self->soundEnabled) {
                            Name name;
                            Octaword_fromText(&name, D_00701CC8);
                            vibration_play(self->sound, &name, 1.0f, 1.0f);
                        }
                    } else {
                        s32 reactions[] = {4, 4, 4, 5, 5};
                        f32 amount = self->other->stats->multiplier * self->stats->power[self->index] * 5.25f;
                        f32 zero = 0.0f;
                        f32 remaining = self->other->guard - (amount <? 0.7f);
                        self->other->guard = zero >? remaining;
                        if (remaining < 0.0f) {
                            if (self->soundEnabled) {
                                Name name;
                                Octaword_fromText(&name, D_00701C50);
                                vibration_play(self->sound, &name, 1.0f, 1.0f);
                            }
                            self->other->next = self->index;
                            ApeFistChar_forceState(self->other, 5);
                            ApeFistChar_playSound(self->other, 6);
                        } else {
                            if (self->soundEnabled) {
                                Name name;
                                Octaword_fromText(&name, D_00701C40);
                                vibration_play(self->sound, &name, 1.0f, 1.0f);
                            }
                            self->other->blocked = 1;
                            ApeFistChar_playSound(self->other, reactions[self->index]);
                        }
                        ApeFistChar_showEffect(self, 3);
                    }
                    /* matching device: preserve the byte flag until the final edge test. */
                    bool edge = false;
                    if (self->arena->limit <= self->other->position[0] ||
                        self->other->position[0] <= -self->arena->limit ||
                        self->other->blocked == 1)
                        edge = true;
                    s32 flag = (u8)edge;
                    asm("" : "+r"(flag) : "r"(edge));
                    if (flag)
                        self->recoil = -0.25f;
                    self->triggered = 0;
                    self->active = -1;
                    Task_nextStep(step);
                    Task_pushStep(step, 3, 0);
                    break;
                }
            } else {
                self->triggered = 0;
                self->active = -1;
                Task_nextStep(step);
            }
        }
        /* fall through */
    case 2: {
        self->rate = 1.0f;
        self->other->rate = 1.0f;
        f32 t = progress(self);
        Move &move = D_00694470[self->index];
        if (t < move.cancel) {
            if (self->request != 3) {
                if (self->request != 4)
                    break;
            }
            self->active = -1;
            ApeFistChar_changeState(self, -1, step);
        } else if (move.recover + (1.0f - move.recover) * self->recovery <= t) {
            if (self->index == 2 && !self->triggered) {
                ApeFistChar_playSound(self, 16);
                self->triggered = 1;
            }
            self->active = -1;
            if (self->request == 6) {
                self->recovery += 0.1f;
                if (self->recovery > 1.0f)
                    self->recovery = 1.0f;
            }
            ApeFistChar_changeState(self, -1, step);
        }
        break;
    }
    case 3: {
        f32 rate = self->rate;
        rate -= 0.75f;
        if (rate <= 0.0f) {
            rate = 0.0f;
            Task_nextStep(step);
            if (self->other->state == 7)
                Task_pushStep(step, 0x80000000, 4);
        }
        self->rate = rate;
        self->other->rate = rate;
        break;
    }
    case 4: {
        f32 rate = self->rate;
        rate += 0.15f;
        if (rate >= 1.0f) {
            rate = 1.0f;
            Task_popStep(step);
        }
        self->rate = rate;
        self->other->rate = rate;
        break;
    }
    }
    ApeFistChar_move(self);
    ApeFistChar_updateModel(self);
}
