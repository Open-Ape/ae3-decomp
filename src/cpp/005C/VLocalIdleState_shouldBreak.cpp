#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct Name { s128 a, b; };

struct Shot { ~Shot(); };

/* The iterator and queue follow the layout of a deque of pointers. */
struct ShotIterator {
    Shot **cur, **first, **last, **node;
    ShotIterator(Shot **c, Shot **f, Shot **l, Shot **n) : cur(c), first(f), last(l), node(n) {}
};
struct ShotQueue {
    Shot ***map;
    u32 mapSize;
    Shot **startCur, **startFirst, **startLast, **startNode;
    Shot **finishCur, **finishFirst, **finishLast, **finishNode;
};

/* Field names are inferred from the state tests and the queue drain. */
struct Owner {
    u8 pad0[0x320];
    Name state;
    u8 pad340[0x480 - 0x340];
    u8 touched, fired, finished;
    u8 pad483[0x5C4 - 0x483];
    u8 dead;
    u8 pad5C5[0x68C - 0x5C5];
    s32 health;
    u8 pad690[0x708 - 0x690];
    ShotQueue shots;
    u8 pad730[0x9C0 - 0x730];
    s32 idle;
    u8 pad9C4[0xA70 - 0x9C4];
    u8 started;

    bool idleQueue() const { return shots.finishCur == shots.startCur; }
    bool is(const Name &name) const
    {
        return sameName(state.a, name.a) && sameName(state.b, name.b);
    }
};
struct Action {
    u8 pad[0x14];
    Owner *owner;
};

static inline s32 larger(s32 a, s32 b) { return a < b ? b : a; }

extern "C" {
extern const Name D_00716370, D_00716390, D_007163B0;
ShotIterator *deque_decrementIterator_DamageRecord(ShotIterator *);
s32 DamageRecord_getDamage(Shot *);
void DamageRecord_destruct(Shot *);
void deque_popBack_DamageRecord(ShotQueue *);
void _ZdlPv(void *);

/* Counts the oldest stored hit and tells whether the object has to break: touched, run over by the RC car, or without
 * hit points, depending on its type. */
bool VLocalIdleState_shouldBreak(Action *self)
{
    Owner *owner = self->owner;
    if (owner->dead)
        return true;
    Name touch = D_00716370;
    if (owner->is(touch)) {
        if (owner->touched)
            return true;
    } else {
        Name mecha = D_00716390;
        if (owner->is(mecha)) {
            if (owner->finished)
                return true;
        } else {
            Name tank = D_007163B0;
        }
    }
    if (!owner->fired)
        return false;
    if (!owner->started)
        owner->started = 1;
    if (owner->health < 0)
        return false;
    if (owner->health > 0) {
        bool empty = owner->idleQueue();
        owner->fired = 0;
        if (!empty) {
            ShotIterator last(owner->shots.finishCur, owner->shots.finishFirst,
                              owner->shots.finishLast, owner->shots.finishNode);
            deque_decrementIterator_DamageRecord(&last);
            Shot *shot = *last.cur;
            s32 damage = DamageRecord_getDamage(shot);
            if (damage > 0)
                self->owner->idle = 0;
            Owner *target = self->owner;
            s32 health = target->health - damage;
            target->health = larger(0, health);
            deque_popBack_DamageRecord(&target->shots);
            if (shot) {
                DamageRecord_destruct(shot);
                _ZdlPv(shot);
            }
        }
    }
    return self->owner->health == 0;
}
}
