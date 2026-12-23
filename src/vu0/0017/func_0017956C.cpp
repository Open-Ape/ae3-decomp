/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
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
s32 func_0044BE58(History *, Hit *);
s32 func_001807B8(void *);
s32 func_00221668(s32);
Matrix *func_00275FF8(Body *);
void func_0020D1B0(void **, s32, s32, s128, s128, s128);
/* matching device: the caller also passes a position, which the definition does not name. */
void func_0020C62C(void *, s128, s128, f32, f32);
extern Name D_006CE930, D_006CE950, D_006CE970;
extern Name D_006CE990, D_006CE9B0, D_006CE9D0, D_006CE9F0;
extern s32 D_0064991C;
extern s8 D_00732170;
extern void *D_00732178;
extern u8 D_006A66C8[];
void func_0019A4CC(void *, u8);
s32 func_0018C220(s32 *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_00275EB8(Body *, s32);
void func_0017DA18(void *);
s32 func_0017C39C(Control *, s32);
const Name *func_00275D5C(Body *, s32);
s32 func_0018B5E8(void *, s32);
void func_0017F138(void *, f32);
void func_00239630(void *);
}

/* matching device: a byte copy, so the name constants keep their order around the other stores. */
static inline void load(Name &to, const Name &from) { __builtin_memcpy(&to, &from, sizeof(Name)); }

static inline s32 equal(s128 a, s128 b)
{
    typedef short Halves __attribute__((vector_size(16)));
    s128 mask = m2c_ee_pceqw(a, b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = ~(u64)full;
    s32 result;
    /* matching device: reduce the packed mask to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(bits));
    return result;
}

static inline bool sameName(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

static inline bool named(const Settings *s, Name &other, const Name &from)
{
    load(other, from);
    return equal(s->name.lo, other.lo) && equal(s->name.hi, other.hi);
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
    Name current = *func_00275D5C(owner->model->body, 0);
    Name jump, spawn, idle, landing;
    if (stateOf(control, p) == 1 || stateOf(control, p) == 13 ||
        (stateOf(control, p) == 15 && (load(jump, D_006CE990), sameName(current, jump))) ||
        (named(owner->model->settings, spawn, D_006CE9B0) &&
         ((load(idle, D_006CE9D0), sameName(current, idle)) || (load(landing, D_006CE9F0), sameName(current, landing)))))
        play = true;
    return play;
}

static inline bool react(Actor *p)
{
    Owner *owner = p->owner;
    if (willing(p, owner)) {
        func_0018B5E8(owner->reaction, 1);
        owner->body = owner->model->body;
        func_0017F138(&owner->timer, 0.75f);
        func_0018B5E8(owner->reaction, 3);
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

extern "C" s32 func_0017956C(Actor *p, void *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!func_001807B8(source))
        return 0;
    p->damage = hit->amount;
    Attachment *attachment = &p->attachment;
    if (p->attachment.active)
        func_0019A4CC(attachment, 0);
    func_0018C220(&p->sound);

    f32 facing = Dot(Normalize(SetY(hit->direction, 0.0f)), p->body->direction);
    if (facing < 0.0f) {
        s128 position = p->body->position;
        Name name;
        if (p->damage > STRONG_HIT)
            load(name, D_006CE930);
        else
            load(name, D_006CE950);
        func_0036252C(&name, position, 0x40, 0x40, 0, 0, 0, 1.0f);
    } else if (p->damage > 0.0f) {
        p->damage += p->settings->extra;
        s128 position = p->body->position;
        Name name;
        load(name, D_006CE970);
        func_0036252C(&name, position, 0x40, 0x40, 0, 0, 0, 1.0f);
        func_00239630(p->trigger);
    }

    p->health -= p->damage;
    if (p->health <= 0.0f) {
        void **effects = p->effects;
        Body *body = p->body;
        body->active = 0;
        body->enabled = 0;
        func_00275EB8(body, 0);
        p->delay = 2.0f;
        s128 axis = p->body->direction;
        s128 point = func_00275FF8(p->body)->row[3];
        func_0020D1B0(effects, 0, facing >= 0.0f, point, axis, p->offset);
        if (facing >= 0.0f && !p->effects[1]) {
            if (!D_00732170) {
                D_00732170 = 1;
                D_00732178 = D_006A66C8;
            }
            p->handler = &D_00732178;
            func_0017DA18(p->emitter);
        }
        if (!func_00221668((s32)source)) {
            for (s32 i = 0; i < 2; i++) {
                void *effect = effects[i];
                if (effect) {
                    s128 position = func_00275FF8(p->body)->row[3];
                    func_0020C62C(effect, p->last.direction, position, 0.1f, 1.0f);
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
    return func_0017C39C(control, 4) != 0;
}
