#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"

namespace {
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
typedef int Word4 __attribute__((vector_size(16)));
/* matching device: word vectors keep the name reads after the health store. */
struct Name { Word4 lo, hi; };
struct Settings { u8 pad[0x58]; f32 extra; };
struct Actor {
    u8 pad[0xC];
    Settings *settings;
    void *model;
    u8 pad14[0xC];
    History hits;
    u8 pad2B0[0xD0];
    u8 timer[0x18], state[0x5C];
    f32 health;
    u8 pad3F8[8], effect[0xA0], trigger[0x10];
};
}

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
s32 isPlayer(s32);
extern s32 D_0064991C;
extern Name D_00735340;
const Name *Puppet_getShapeName(void *, s32);
s128 Zenmai_getPosition(void *);
void playWeakPointHit(s128, s128, f32, f32);
void Pulse_onHit(void *);
s32 gunpod_Machine_dispatch(void *, s32);
void enemy_Flash_begin(void *, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

static inline bool isSameLongName(const Name *n)
{
    return sameName((s128)n->lo, (s128)D_00735340.lo) && sameName((s128)n->hi, (s128)D_00735340.hi);
}

/* Ignores duplicate hits, applies extra damage for the wind-up key, and starts a half-second flash or requests
 * destruction when health runs out. */
extern "C" s32 Gunpod_onHit(Actor *p, void *owner, void *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!enemy_isHurtBy(source))
        return 0;
    if (isPlayer((s32)source) && !D_0064991C)
        return 3;

    const Name *name = Puppet_getShapeName(p->model, part);
    f32 amount = hit->amount;
    s128 direction = hit->direction;
    playWeakPointHit(Zenmai_getPosition(p->effect), direction, amount, 3.0f);
    Pulse_onHit(p->trigger);
    p->health -= hit->amount;
    if (isSameLongName(name))
        p->health -= p->settings->extra;
    if (p->health <= 0.0f) {
        p->health = 0.0f;
        gunpod_Machine_dispatch(owner, 2);
    } else {
        enemy_Flash_begin(p->timer, 0.5f);
        enemy_ActionMachine_dispatch(p->state, 3);
    }
    return 1;
}
