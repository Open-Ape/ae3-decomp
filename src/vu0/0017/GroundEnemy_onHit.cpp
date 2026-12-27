/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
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
struct Name { s128 lo, hi; };
typedef float Vec __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix { s128 row[4]; };
struct Body {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x41];
    u8 active, gapA2[0xD4], enabled;
};
struct Settings {
    u8 pad[0x20];
    Name name;
    u8 gap40[0x1FC];
    f32 extra;
};
struct State;
struct Methods { u8 pad[8]; s32 (*get)(State *); };
struct State { Methods *slots; };
struct Control { void *self; State *state; void *events; };
struct ModelRef { u8 pad[0x10]; Settings *settings; Body *body; };
struct Owner {
    u8 pad[8];
    ModelRef *model;
    u8 gapC[0x174];
    f32 timer;
    Body *body;
    u8 gap188[0x370], reaction[0x134];
    Hit *hit;
    u8 gap630[0x20];
    bool special, falling;
};
struct Attachment { u8 pad[8]; bool active; };
struct Actor {
    u8 gap[0x10];
    Settings *settings;
    Body *body;
    u8 gap18[0x58];
    Owner *owner;
    Control control;
    u8 gap80[0x28];
    f32 health, damage; /* what is left, and what the last hit has taken */
    u8 gapB0[0x10];
    f32 delay;
    u8 gapC4[0x17C];
    s128 offset;
    u8 gap250[0x24];
    s32 sound;
    u8 gap278[0xB8];
    Hit last;
    History hits;
    u8 emitter[0xA0], trigger[0x24];
    void *handler;
    u8 gap6D8[0x1D8];
    Attachment attachment;
    u8 gap8BC[0xC];
    void *effects[2];
};
}

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
s32 isPlayer(s32);
Matrix *Puppet_getMatrix(Body *);
void EnemyDebris_addPiece(void **, s32, s32, s128, s128, s128);
/* matching device: the caller also passes a position, which the definition does not name. */
void Debris_launch(void *, s128, s128, f32, f32);
extern Name D_006CE930, D_006CE950, D_006CE970;
extern Name D_006CE990, D_006CE9B0, D_006CE9D0, D_006CE9F0;
extern s32 D_0064991C;
extern s8 D_00732170;
extern void *D_00732178;
extern u8 GroundEnemy_KeyGoneListener_vtable[];
void enemy_Flame_setActive(void *, u8);
s32 enemySound_clearHandle(s32 *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void Puppet_setCulling(Body *, s32);
void Zenmai_fallOff(void *);
s32 zak_gnd_Machine_dispatch(Control *, s32);
const Name *Puppet_getMotionName(Body *, s32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Flash_begin(void *, f32);
void Pulse_onHit(void *);
}

/* matching device: a byte copy, so the name constants keep their order around the other stores. */
static inline void load(Name &to, const Name &from) { __builtin_memcpy(&to, &from, sizeof(Name)); }

static inline bool sameLongName(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline bool named(const Settings *s, Name &other, const Name &from)
{
    load(other, from);
    return sameName(s->name.lo, other.lo) && sameName(s->name.hi, other.hi);
}

static inline s128 Mul(s128 a, s128 b) { return (s128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Sum(s128 v)
{
    Vec d = (Vec)v;
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return (s128)__builtin_mips5900_vaddbc(15, d, d, 4, d);
}
static inline s128 Scale(s128 v, f32 f) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline s128 Normalize(s128 a)
{
    Vec v = (Vec)a;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, q, d);
    return (s128)d;
}

static inline f32 GetX(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 Dot(s128 a, s128 b) { return GetX(Sum(Mul(a, b))); }

static inline s128 SetY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert a scalar in the second word without disturbing z and w. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline s32 stateOf(Control *c, Actor *p)
{
    return c->state->slots->get(p->control.state);
}

/* True when the owner may start its reaction from the current motion. */
static inline bool willing(Actor *p, Owner *owner)
{
    Control *control = &p->control;
    bool play = false;
    Name current = *Puppet_getMotionName(owner->model->body, 0);
    Name jump, spawn, idle, landing;
    if (stateOf(control, p) == 1 || stateOf(control, p) == 13 ||
        (stateOf(control, p) == 15 && (load(jump, D_006CE990), sameLongName(current, jump))) ||
        (named(owner->model->settings, spawn, D_006CE9B0) &&
         ((load(idle, D_006CE9D0), sameLongName(current, idle)) || (load(landing, D_006CE9F0), sameLongName(current, landing)))))
        play = true;
    return play;
}

static inline bool react(Actor *p)
{
    Owner *owner = p->owner;
    if (willing(p, owner)) {
        enemy_ActionMachine_dispatch(owner->reaction, 1);
        owner->body = owner->model->body;
        enemy_Flash_begin(&owner->timer, 0.75f);
        enemy_ActionMachine_dispatch(owner->reaction, 3);
        return true;
    }
    return false;
}

/* More damage than this gives the critical hit effect. */
#ifdef VERSION_SCPS_15096
#define STRONG_HIT 10.0f
#else
#define STRONG_HIT 11.0f
#endif

/* Filters duplicate and ineligible hits, applies damage with a possible directional bonus, prepares debris on fatal
 * hits and requests a flash or damage reaction. */
extern "C" s32 GroundEnemy_onHit(Actor *p, void *source, s32 part, Hit *hit)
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
    p->damage = hit->amount;
    Attachment *attachment = &p->attachment;
    if (p->attachment.active)
        enemy_Flame_setActive(attachment, 0);
    enemySound_clearHandle(&p->sound);

    f32 facing = Dot(Normalize(SetY(hit->direction, 0.0f)), p->body->direction);
    if (facing < 0.0f) {
        s128 position = p->body->position;
        Name name;
        if (p->damage > STRONG_HIT)
            load(name, D_006CE930);
        else
            load(name, D_006CE950);
        sound_playAt(&name, position, 0x40, 0x40, 0, 0, 0, 1.0f);
    } else if (p->damage > 0.0f) {
        p->damage += p->settings->extra;
        s128 position = p->body->position;
        Name name;
        load(name, D_006CE970);
        sound_playAt(&name, position, 0x40, 0x40, 0, 0, 0, 1.0f);
        Pulse_onHit(p->trigger);
    }

    p->health -= p->damage;
    if (p->health <= 0.0f) {
        void **effects = p->effects;
        Body *body = p->body;
        body->active = 0;
        body->enabled = 0;
        Puppet_setCulling(body, 0);
        p->delay = 2.0f;
        s128 axis = p->body->direction;
        s128 point = Puppet_getMatrix(p->body)->row[3];
        EnemyDebris_addPiece(effects, 0, facing >= 0.0f, point, axis, p->offset);
        if (facing >= 0.0f && !p->effects[1]) {
            if (!D_00732170) {
                D_00732170 = 1;
                D_00732178 = GroundEnemy_KeyGoneListener_vtable;
            }
            p->handler = &D_00732178;
            Zenmai_fallOff(p->emitter);
        }
        if (!isPlayer((s32)source)) {
            for (s32 i = 0; i < 2; i++) {
                void *effect = effects[i];
                if (effect) {
                    s128 position = Puppet_getMatrix(p->body)->row[3];
                    Debris_launch(effect, p->last.direction, position, 0.1f, 1.0f);
                }
            }
        }
    } else if (react(p)) {
        return 1;
    }

    Hit *last = &p->last;
    p->last = *hit;
    Control *control = &p->control;
    Owner *owner = p->owner;
    bool falling = stateOf(control, p) == 5;
    owner->hit = last;
    owner->falling = falling;
    p->owner->special = D_0064991C == 2;
    return zak_gnd_Machine_dispatch(control, 4) != 0;
}
