#include "game/entity/BarrelEntity.h"

typedef int Words __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

struct Item { u32 data; };

/* matching device: a hit that is filled in with integer fields; vector fields change the order of the stores. */
struct HitWords {
    s128 direction, position;
    f32 power;
    s128 kind;
    s64 serial;
};

extern "C" {
s32 DamageReceiver_getReaction(void *, const Hit *);
s32 colorFlash_getDamageKeys(void);
void boss_ColorFlash_start(void *, s32, f32, f32);
void DamageRecord_construct(Item *, Entity *, s32, const Hit *, f32);
void DamageRecord_destruct(Item *);
f32 Timer_get(f32 *);
void playSoundIfNamed(Name *);
s32 entity_existsAndIsPlayer(Entity *);
f32 Vector_dot(Vec, Vec);
extern s64 D_006A2F28;
extern s128 D_00715CF0;
extern const Name D_00715D00;
}

/* matching device: pack the low words of two lanes. */
static inline Words Pair(f32 y, f32 x)
{
    Words pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(x));
    return pair;
}

extern "C" s32 BarrelEntity_onHit(BarrelEntity *self, Entity *actor, s32 shape, const Hit *hit)
{
    if (Timer_get(&self->hitTime) > 0.1f) {
        if (entity_existsAndIsPlayer(actor)) {
            Vec d = __builtin_mips5900_vsub(15, actor->position, self->position, actor->position);
            if (__builtin_sqrtf(Vector_dot(d, d)) < 80.0f) {
                s64 serial = D_006A2F28++;
                Words xy = Pair(100.0f, 0.0f);
                Words zw = Pair(0.0f, 0.0f);
                HitWords back;
                /* matching device: keep the serial live until the final store through msg. */
                HitWords *msg = &back;
                back.position = 0;
                back.direction = (s128)__builtin_mips5900_ppacw(zw, xy);
                back.power = 10.0f;
                back.kind = D_00715CF0;
                msg->serial = serial;
                actor->onHit(self, 0, (const Hit *)msg);
            }
        }
        self->hitTime = 0.0f;
        self->broken = true;
        boss_ColorFlash_start(&self->shake, colorFlash_getDamageKeys(), 1.0f, 1.0f);
        Name name = D_00715D00;
        playSoundIfNamed(&name);
        Item *old = (Item *)self->damage;
        if (old) {
            DamageRecord_destruct(old);
            ::operator delete(old);
            self->damage = 0;
        }
        DamageReceiver_getReaction(self->reactions, hit);
        f32 power = hit->power;
        Item *item = (Item *)::operator new(sizeof(Item));
        DamageRecord_construct(item, actor, shape, hit, power);
        self->damage = item;
        return 1;
    }
    return 0;
}
