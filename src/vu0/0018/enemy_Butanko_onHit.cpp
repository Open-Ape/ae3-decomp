/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"

namespace {
/* Layouts inferred from the five-quadword hit copy, the duplicate check,
   and the body, state and effect accesses. */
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
typedef float Vec __attribute__((vector_size(16)));
struct Matrix { s128 row[4]; };
struct Body {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x41];
    u8 active;
};
struct Settings { u8 pad[0x23C]; f32 extra; };
struct Reaction;
struct Slots { u8 pad[8]; s32 (*get)(Reaction *); };
struct Reaction { Slots *slots; };
struct Owner { u8 pad[4]; Reaction *state; };
struct Actor {
    u8 gap[0x1C];
    Settings *settings;
    Body *body;
    u8 gap24[0x4C];
    s128 offset;
    u8 gap80[0x20];
    History hits;
    Hit last;
    u8 gap380[0x198];
    Reaction *state;
    u8 gap51C[0xF8], timer[0x20];
    s32 count;
    u8 reaction[0x54], stage[0x11C];
    s32 mode;
    u8 gap7AC[8];
    f32 health;
    u8 gap7B8[8], flag;
    u8 gap7C1[0xF], emitter[0xC4];
    void *handler;
    u8 gap898[8], childOwner[0x10], child[0x3C4];
    u8 active;
    u8 gapC75[0x11B];
    void *effect, *secondary;
};
}

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
s32 isPlayer(s32);
Matrix *Puppet_getMatrix(Body *);
void EnemyDebris_addPiece(void **, s32, s32, s128, s128, s128);
s32 Debris_launch(void *, s128, s128, f32, f32);
extern const s128 D_006D0D20;
extern const Name D_006D0D30, D_006D0D50, D_006D0D70, D_006D0D90, D_006D0DB0;
extern s32 D_0064991C;
extern s8 D_00732B50;
extern void *D_00732B58;
extern u8 enemy_Butanko_KeyGoneListener_vtable[];
s32 butanko_playSound(void *, s128, f32);
s32 Puppet_getShapeCount(Body *);
s32 enemy_Shield_onHit(void *, void *, void *, s32, Hit *);
s32 enemy_ActionMachine_dispatch(void *, s32);
void Zenmai_fallOff(void *);
s32 shield_Machine_dispatch(void *, s32);
s32 zak_btk_Machine_dispatch(Owner *, s32);
void enemy_Flash_begin(void *, f32);
}

static inline Vec normalized(Vec v)
{
    /* matching device: use the constant W lane of vf0 for the numerator. */
    register Vec zero asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: preserve the squared length in vf3. */
    register Vec len asm("vf3") = d;
    /* matching device: keep the input direction in vf2. */
    register Vec dir asm("vf2") = v;
    /* matching device: keep both values live through the reciprocal square root. */
    asm("" : "+j"(len), "+j"(dir));
    d = len;
    v = dir;
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    /* matching device: reuse the squared length register for the unit vector. */
    register Vec result asm("vf3") = __builtin_mips5900_vmulf(15, v, inv, d);
    /* matching device: keep the unit vector in vf3 for the dot product. */
    asm("" : "+j"(result));
    return result;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the packed dot product. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

static inline void updateEffect(Actor *p, void *source, void **slot, const Hit *hit)
{
    if (isPlayer((s32)source))
        return;
    void *effect = *slot;
    if (effect) {
        s128 position = Puppet_getMatrix(p->body)->row[3];
        Debris_launch(effect, hit->direction, position, 0.1f, 1.0f);
    }
}

/* Checks for a shield block, applies extra damage for a hit from behind and starts the damage or destruction response
 * for an accepted hit. */
extern "C" s32 enemy_Butanko_onHit(Actor *p, Owner *owner, void *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    /* Read the slot from the history before advancing its cursor. */
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!enemy_isHurtBy(source))
        return 0;
    p->last = *hit;
    Name name;
    if (!sameName(p->last.kind, D_006D0D20) && p->mode == 1) {
        void *childOwner = p->childOwner;
        void *child = p->child;
        if (p->active) {
            if (!D_0064991C) {
                s128 position = p->body->position;
                name = D_006D0D30;
                butanko_playSound(&name, position, 1.0f);
                return 3;
            }
            /* The two lookups are separate calls even with the same body. */
            s32 partIndex = Puppet_getShapeCount(p->body);
            s32 count = Puppet_getShapeCount(p->body);
            if (partIndex >= count) {
                enemy_Shield_onHit(child, childOwner, source, partIndex - count, hit);
                p->last.amount = 0.0f;
            }
        }
    }

    s32 weak = 0;
    p->health -= p->last.amount;
    if (dot((Vec)p->body->direction, normalized((Vec)p->last.direction)) > 0.0f) {
        p->health -= p->settings->extra;
        weak = 1;
    }
    if (p->health <= 0.0f) {
        s128 position = p->body->position;
        if (weak)
            name = D_006D0D50;
        else
            name = D_006D0D70;
        butanko_playSound(&name, position, 1.0f);
        p->health = 0.0f;
        enemy_ActionMachine_dispatch(p->stage, 2);
        if (p->mode != 2) {
            Body *body = p->body;
            s128 direction = body->direction;
            body->active = 0;
            s128 point = Puppet_getMatrix(body)->row[3];
            EnemyDebris_addPiece(&p->effect, 0, weak != 0, point, direction, p->offset);
            updateEffect(p, source, &p->effect, hit);
            if (weak && !p->secondary) {
                if (!D_00732B50) {
                    D_00732B50 = 1;
                    D_00732B58 = enemy_Butanko_KeyGoneListener_vtable;
                }
                p->handler = &D_00732B58;
                Zenmai_fallOff(p->emitter);
                updateEffect(p, source, &p->secondary, &p->last);
            }
        }
        if (p->mode == 1)
            shield_Machine_dispatch(p->childOwner, 2);
        zak_btk_Machine_dispatch(owner, 4);
    } else {
        s128 position = p->body->position;
        if (weak)
            name = D_006D0D90;
        else
            name = D_006D0DB0;
        butanko_playSound(&name, position, 1.0f);
        if (p->mode == 2 && owner->state->slots->get(owner->state) == 10)
            p->flag = 1;
        Reaction *target = p->state;
        /* matching device: split the table and argument loads. */
        asm("" : "+r"(target));
        if (target->slots->get(p->state) == 1) {
            p->count = 0;
            enemy_Flash_begin(p->timer, 0.5f);
            enemy_ActionMachine_dispatch(p->reaction, 3);
        } else {
            zak_btk_Machine_dispatch(owner, 3);
        }
    }
    return 1;
}
