#include "common.h"

typedef int Words __attribute__((vector_size(16)));

/* Hit fields inferred from the five-quadword copy and the duplicate check. */
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History { Hit entry[8]; s32 next; };
struct Name { s128 lo, hi; };
struct Body { u8 pad[0x40]; s128 position; };
struct Actor {
    u8 gap[0x14];
    Body *body;
    u8 gap18[8];
    History hits;
    Hit last;
    u8 gap300[0x14C];
    u8 shake[0x24], reaction[0x64];
    f32 health;
};

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
extern const Name D_006D1F40, D_006D1F60;
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 zak_gen_Machine_dispatch(void *, s32);
void enemy_Flash_begin(void *, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

static inline void playSound(const Name *name, s128 position)
{
    sound_playAt(name, position, 64, 64, 0, 0, 0, 1.0f);
}

/* Records a hit once, applies its damage and starts the hurt or the defeat reaction. */
extern "C" s32 SkyGenerator_onHit(Actor *self, void *owner, void *source, s32, Hit *hit)
{
    History *ring = &self->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    s32 index = self->hits.next;
    s32 slot = ring->next;
    self->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!enemy_isHurtBy(source))
        return 0;

    self->last = *hit;
    self->health -= hit->amount;
    Name name;
    if (self->health <= 0.0f) {
        s128 position = self->body->position;
        name = D_006D1F40;
        playSound(&name, position);
        self->health = 0.0f;
        zak_gen_Machine_dispatch(owner, 2);
    } else {
        s128 position = self->body->position;
        name = D_006D1F60;
        playSound(&name, position);
        enemy_Flash_begin(self->shake, 0.35f);
        enemy_ActionMachine_dispatch(self->reaction, 3);
    }
    return 1;
}
