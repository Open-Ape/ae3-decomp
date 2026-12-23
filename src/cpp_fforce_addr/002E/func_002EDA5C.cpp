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
s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
void func_0025B208(void *, s32, s32);
void func_0025B2E0(void *);
void func_002EBF94(Actor *, Move *);
void func_002ED3DC(Actor *, s32, void *);
void func_002ED498(Actor *, s32);
s32 func_002ED174(Actor *, s32);
void func_002EC0C0(Actor *);
void func_002EB964(Actor *);
f32 func_002EB8F0(Actor *);
Handle func_002ECB58(Actor *, s32);
void Octaword_fromText(Name *, const char *);
void func_0028FA34(s32, Name *, f32, f32);
}

static inline f32 progress(Actor *self)
{
    return self->model->time / self->duration;
}

static inline f32 damage(Actor *self)
{
    return self->other->stats->multiplier * self->stats->power[self->index] / self->defense;
}

extern "C" void func_002EDA5C(Actor *self, void *step)
{
    switch (func_0025B1E0(step)) {
    case 0: {
        s32 starts[] = {1, 2, 2, 2, 2};
        self->active = -2;
        self->triggered = 0;
        func_002ED174(self, starts[self->index]);
        func_002EBF94(self, &D_00694470[self->index]);
        if (self->soundEnabled) {
            Name name;
            Octaword_fromText(&name, D_00701CC0);
            func_0028FA34(self->sound, &name, 1.0f, 1.0f);
        }
        func_0025B2AC(step);
        break;
    }
    case 1:
        if ((D_00694470 + self->index)->start < progress(self)) {
            if (!self->triggered) {
                s32 attacks[] = {11, 12, 13, 14, 15};
                func_002ED174(self, attacks[self->index]);
                self->triggered = 1;
            }
            if (progress(self) < (D_00694470 + self->index)->end) {
                self->active = self->index;
                if (func_002EB8F0(self) <= D_00694470[self->index].range && self->other->health != 0.0f) {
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
                                func_002ECB58(other, 5);
                            } else {
                                func_002ECB58(self, 1);
                            }
                        }
                        self->other->next = self->index;
                        func_002ED498(self->other, 7);
                        s32 reactions[] = {7, 8, 9, 10, 10};
                        func_002ED174(self->other, reactions[self->index]);
                        if (self->soundEnabled) {
                            Name name;
                            Octaword_fromText(&name, D_00701CC8);
                            func_0028FA34(self->sound, &name, 1.0f, 1.0f);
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
                                func_0028FA34(self->sound, &name, 1.0f, 1.0f);
                            }
                            self->other->next = self->index;
                            func_002ED498(self->other, 5);
                            func_002ED174(self->other, 6);
                        } else {
                            if (self->soundEnabled) {
                                Name name;
                                Octaword_fromText(&name, D_00701C40);
                                func_0028FA34(self->sound, &name, 1.0f, 1.0f);
                            }
                            self->other->blocked = 1;
                            func_002ED174(self->other, reactions[self->index]);
                        }
                        func_002ECB58(self, 3);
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
                    func_0025B2AC(step);
                    func_0025B208(step, 3, 0);
                    break;
                }
            } else {
                self->triggered = 0;
                self->active = -1;
                func_0025B2AC(step);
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
            func_002ED3DC(self, -1, step);
        } else if (move.recover + (1.0f - move.recover) * self->recovery <= t) {
            if (self->index == 2 && !self->triggered) {
                func_002ED174(self, 16);
                self->triggered = 1;
            }
            self->active = -1;
            if (self->request == 6) {
                self->recovery += 0.1f;
                if (self->recovery > 1.0f)
                    self->recovery = 1.0f;
            }
            func_002ED3DC(self, -1, step);
        }
        break;
    }
    case 3: {
        f32 rate = self->rate;
        rate -= 0.75f;
        if (rate <= 0.0f) {
            rate = 0.0f;
            func_0025B2AC(step);
            if (self->other->state == 7)
                func_0025B208(step, 0x80000000, 4);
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
            func_0025B2E0(step);
        }
        self->rate = rate;
        self->other->rate = rate;
        break;
    }
    }
    func_002EC0C0(self);
    func_002EB964(self);
}
