#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

/* Field types inferred from the name test, duration query and timer writes. */
struct Name {
    s128 lo, hi;
    bool empty() const { return emptyName(lo) && emptyName(hi); }
};
struct Model { u8 pad[0xFC]; void *data; };
struct Actor {
    u8 pad[0x140];
    Name name;
    u8 pad160[0x4EC];
    Model *model;
};
extern "C" f32 game_pictureTime;
struct Timer {
    Actor *actor;
    f32 duration, value, step;
    void set(Actor *owner, f32 length, f32 initial) {
        actor = owner;
        duration = length;
        value = initial == 0.0f ? length : initial;
        step = game_pictureTime;
    }
};
struct Self {
    u8 pad[0x14];
    Actor *actor;
    u8 pad18[0x44];
    u8 event[0x74];
    f32 initial;
    u8 padD4[0x14];
    u8 data[8];
    Timer timer;
};
extern "C" {
f32 Animator_getLength(void *, s32);
void EnemyGenerator_request(void *, s32);
void enemySpawn_releaseEnemy(void *);

/* Begins one appearance: starts the motion of the object, such as a door, and asks for an enemy now or after the delay
 * sdelay. */
void State_enemyspawn_startSpawn(Self *self)
{
    Actor *actor = self->actor;
    if (!actor->name.empty()) {
        self->timer.set(actor, Animator_getLength(actor->model->data, 0), self->initial);
        if (self->initial == 0.0f)
            EnemyGenerator_request(self->event, 1);
    } else {
        self->timer.set(actor, 0.0f, self->initial);
        if (self->initial == 0.0f) {
            EnemyGenerator_request(self->event, 1);
            enemySpawn_releaseEnemy(self->data);
        }
    }
}
}
