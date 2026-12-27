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
struct Name { s128 lo, hi; };
struct Settings { u8 pad[0x24]; f32 threshold; };
struct Actor {
    u8 gap[0x1C];
    Settings *settings;
    u8 gap20[8];
    void *model;
    u8 gap2C[0x54];
    History hits;
    Hit last;
    u8 gap360[0x244];
    u8 timer[0x6C], state[0x40], reaction[0x14];
    void *source;
    u8 gap668[0x6C];
    f32 health, total;
    u8 gap6DC[0x94];
    u8 first[0xA0], trigger1[0x30], second[0xA0], trigger2[0xE0];
    u8 child[0x530], owner[0x10];
};
}

extern "C" {
/* matching device: the matched definition takes the history as an integer address. */
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
s32 isPlayer(s32);
s32 Puppet_getShapeCount(void *);
s32 Gunpod_onHit(void *, void *, void *, s32, Hit *);
/* matching device: the matched definition takes the object as an integer address. */
s32 rcCar_isCar(void *);
const Name *Puppet_getShapeName(void *, s32);
s32 stage_isSnakeGame();
s32 isSlingshot(void *);
extern s32 D_0064991C, D_0063F588[];
extern const Name D_00735360, D_00735380, D_006D55B0, D_006D55D0;
void elephant_playSound(const Name *, s128, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 zak_zou_Machine_dispatch(void *, s32);
/* matching device: the matched definition returns an integer, which is unused here. */
void hit_level_Machine_dispatch(void *, s32);
s128 Zenmai_getPosition(void *);
void playWeakPointHit(s128, s128, f32, f32);
void Pulse_onHit(void *);
s32 hit_level_classifyDamage(f32);
}

static inline bool sameLongName(const Name &a, const Name &b)
{
    return sameNameAsm4(a.lo, b.lo) && sameNameAsm4(a.hi, b.hi);
}

/* Reaction number for a damage amount. */
static inline s32 pick(f32 x) { return D_0063F588[hit_level_classifyDamage(x)]; }

/* Forwards gun hits to the gunpod and normally blocks player and slingshot hits outside the two weak points, except in
 * the Snake game. */
extern "C" s32 Elephant_onHit(Actor *p, void *owner, void *source, s32 part, Hit *hit)
{
    s32 count = Puppet_getShapeCount(p->model);
    if (part >= count)
        return Gunpod_onHit(p->child, p->owner, source, part - count, hit);
    History *ring = &p->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!enemy_isHurtBy(source))
        return 0;
    if (rcCar_isCar(source))
        return 0;

    const Name *key = Puppet_getShapeName(p->model, part);
    s32 first = sameLongName(*key, D_00735360);
    /* matching device: without the pin the flag inherits v0 from the name pointer. */
    register s32 second asm("t7") = sameLongName(*key, D_00735380);
    s32 weak = first || second;
    Name name;
    if (!weak && !stage_isSnakeGame() &&
        (isPlayer((s32)source) || isSlingshot(source)) && !D_0064991C) {
        s128 position = hit->position;
        name = D_006D55B0;
        elephant_playSound(&name, position, 1.0f);
        return 3;
    }
    enemy_ActionMachine_dispatch(p->state, 1);
    p->health -= hit->amount;
    p->total += hit->amount;
    if (p->total >= p->settings->threshold && p->health > 0.0f) {
        /* Each branch keeps its own copy; the compiler merges the common tail. */
        if (weak) {
            if (zak_zou_Machine_dispatch(owner, 8)) {
                hit_level_Machine_dispatch(p->reaction, 2);
                p->total = 0.0f;
                return 1;
            }
        } else {
            if (zak_zou_Machine_dispatch(owner, 1)) {
                hit_level_Machine_dispatch(p->reaction, 2);
                p->total = 0.0f;
                return 1;
            }
        }
    }
    if (p->health <= 0.0f) {
        p->health = 0.0f;
        zak_zou_Machine_dispatch(owner, 5);
        return 1;
    }

    p->last = *hit;
    if (weak) {
        s128 effect = Zenmai_getPosition(first ? p->first : p->second);
        playWeakPointHit(effect, hit->direction, hit->amount, 2.0f);
        Pulse_onHit(p->trigger1);
        Pulse_onHit(p->trigger2);
        enemy_ActionMachine_dispatch(p->timer, 1);
    } else {
        s128 position = hit->position;
        name = D_006D55D0;
        elephant_playSound(&name, position, 1.0f);
    }
    p->source = source;
    hit_level_Machine_dispatch(p->reaction, pick(hit->amount));
    return 1;
}
