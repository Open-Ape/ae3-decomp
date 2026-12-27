/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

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
/* Passed by value: the caller builds the copy and hands over its address. */
struct Name {
    Words v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};
struct Matrix { Vec x, y, z, pos; };
struct Body { u8 pad[0x40]; s128 position; };
struct State;
struct Slots { void *unused[2]; s32 (*get)(State *); };
struct State { Slots *slots; };
struct Child { u8 pad[4]; State *state; };
struct Actor {
    u8 gap[0x10];
    Body *body;
    u8 gap14[0x6C];
    History hits;
    Hit last;
    u8 gap360[0x364];
    /* matching device: the byte view keeps this store ahead of the hit copy. */
    union { s32 idle; u8 idleBytes[4]; };
    u8 gap6C8[0x218];
    Child childOwner;
    u8 gap8E8[8], child[0xC];
    Body *childBody;
};

extern "C" {
s32 boss_HitHistory_isNew(History *, Hit *);
s32 enemy_isHurtBy(void *);
Matrix *Puppet_getMatrix(Body *);
s32 Puppet_getShapeCount(Body *);
s32 enemy_Shield_onHit(void *, void *, void *, s32, Hit *);
s32 zak_shi_Machine_dispatch(void *, s32);
s32 shieldRobot_playSound(Name, s128, f32);
extern s32 D_0064991C;
extern const Name D_006D3300;
}

static inline Vec forward()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec t = v;
    t = __builtin_mips5900_vmulbc(15, m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, t);
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec normalized(Vec v)
{
    /* The squared length and the unit vector are one variable, so the result takes the length register. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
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

/* Records a hit once; a shielded part refuses it, the carried object takes the higher parts. */
extern "C" s32 ShieldRobot_onHit(Actor *self, void *owner, void *source, s32 part, Hit *hit)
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

    Child *child = &self->childOwner;
    if (child->state->slots->get(self->childOwner.state) != 2) {
        Vec facing = normalized(withY(rotate(*Puppet_getMatrix(self->childBody), forward()), 0.0f));
        if (dot(facing, normalized((Vec)hit->direction)) < 0.0f) {
            if (!D_0064991C) {
                s128 position = self->body->position;
                shieldRobot_playSound(D_006D3300, position, 1.0f);
                return 3;
            }
            part = Puppet_getShapeCount(self->body);
        }
        s32 count = Puppet_getShapeCount(self->body);
        if (part >= count)
            return enemy_Shield_onHit(self->child, child, source, part - count, hit);
    }
    self->idle = 0;
    self->last = *hit;
    zak_shi_Machine_dispatch(owner, 1);
    return 1;
}
