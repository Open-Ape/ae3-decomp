/* matching device: -mvu0-use-vf1-vf31 enables the VU0 translation. */
#include "m2c_ee_packed.h"
#include "common.h"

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
struct Matrix { s128 row[4]; };
struct Body {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x41];
    bool active;
};
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x1C];
    void *effect;
    u8 pad20[0xC];
    Body *body;
    s32 bone;
    u8 pad34[0x4C];
    s128 offset;
    u8 pad90[0x20];
    History hits;
    Hit last;
    u8 pad390[0x20];
    s32 mode;
    u8 pad3B4[0x230];
    u8 timer[0x20];
    s32 count;
    u8 state[0x13C];
    f32 health;
};
}

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
s32 isPlayer(s32);
Matrix *Puppet_getMatrix(Body *);
void EnemyDebris_addPiece(void **, s32, s32, s128, s128, s128);
/* matching device: the call passes a position as well; the matched definition does not name it. */
s32 Debris_launch(void *, s128, s128, f32, f32);
extern const Name D_006D1750, D_006D1770;
void Puppet_markMatrix(Matrix *, Body *, s32);
s32 Puppet_setMatrix(Body *, Matrix *);
void thief_playSound(const Name *, s128, f32);
s32 zak_dro_Machine_dispatch(void *, s32);
void enemy_Flash_begin(void *, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

static inline s128 clearW(s128 xyz)
{
    s128 pair;
    /* matching device: pack Z with a zero W while preserving X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(xyz));
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), xyz);
}

/* Ignores repeated or harmless hits and makes the thief flash or react to damage, creating debris if its health runs
 * out. */
extern "C" s32 enemy_Thief_onHit(Actor *p, void *owner, void *source, s32 part, Hit *hit)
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

    p->last = *hit;
    p->health -= hit->amount;
    Matrix transform;
    Name name;
    if (p->health <= 0.0f) {
        Body *body = p->body;
        body->active = 0;
        Puppet_markMatrix(&transform, body, p->bone);
        Vec pos = (Vec)transform.row[3];
        transform.row[3] = (s128)__builtin_mips5900_vsub(15, pos, (Vec)clearW(p->offset), pos);
        Puppet_setMatrix(p->body, &transform);
        s128 posn = p->body->position;
        name = D_006D1750;
        thief_playSound(&name, posn, 1.0f);
        s128 direction = p->body->direction;
        EnemyDebris_addPiece(&p->effect, 0, 0, Puppet_getMatrix(p->body)->row[3], direction, p->offset);
        if (!isPlayer((s32)source)) {
            void *effect = p->effect;
            if (effect)
                {
                s128 position = Puppet_getMatrix(p->body)->row[3];
                Debris_launch(effect, hit->direction, position, 0.1f, 1.0f);
            }
        }
        zak_dro_Machine_dispatch(owner, 5);
    } else {
        s128 posn = p->body->position;
        name = D_006D1770;
        thief_playSound(&name, posn, 1.0f);
        if (p->mode) {
            zak_dro_Machine_dispatch(owner, 4);
        } else {
            p->count = 0;
            enemy_Flash_begin(p->timer, 0.5f);
            enemy_ActionMachine_dispatch(p->state, 3);
        }
    }
    return 1;
}
