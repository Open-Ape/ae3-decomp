// ReturnBulletEntity_onHit: a hit on a homing shot. The hit is added to the history; then the shot either turns to
// the nearest target in front of it, with an effect in the new direction, or sends its last message and removes
// itself.
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"
#include "game/entity/ReturnBulletEntity.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
/* matching device: Hit with quadwords instead of vectors, for the copy into the history. */
struct HitWords {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct Handle { u16 index, generation; };
struct Contact { Entity *target; s32 part; };
struct Contacts { Contact *data; s32 count; u8 active; u8 pad[7]; };
struct Pair { f32 limits[8]; } __attribute__((aligned(16)));
struct Event { Entity *self; s128 position; Vec velocity, direction; };
}

/* matching device: func_00238C80 takes the direction as four words here and as a 128-bit integer in its own file. */
extern "C" {
s32 func_0044BE58(ReturnBulletEntityHits *, const Hit *);
s32 isPlayer(s32);
void func_0028552C(Contacts *, s128, f32, Entity *, u8);
void EntityHandle_assign(Entity **, Entity *);
Entity *func_0020B468(Entity **);
s32 func_00238C80(void *, s128, Pair *, m2c_ee_v4si, f32);
s32 func_001651E4(void *);
s32 *func_0016533C(void *);
void func_0016525C(void *, s32);
void func_0044BE94(Contacts *);
void func_00239494(void *, u32, Event);
void Entity_kill(Entity *);
}

static inline Vec normalized(Vec v)
{
    /* matching device: use the constant W lane of vf0 for the numerator. */
    register Vec zero asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the packed dot product. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

/* matching device: same as normalized, but the result stays in the register of the input. */
static inline Vec normalizedInPlace(Vec v)
{
    register Vec zero asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec horizontal(Vec value)
{
    s128 v = (s128)value;
    s128 xy;
    /* matching device: replace Y with the low word of the zero scalar. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline s32 equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce four equal words to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline Vec delta(Vec to, Vec from)
{
    return __builtin_mips5900_vsub(15, to, from, to);
}

static inline bool sameName(const Entity *other, const ReturnBulletEntity *p)
{
    return equal(other->name.lo, p->name.lo) && equal(other->name.hi, p->name.hi);
}
static inline bool differentName(const Entity *other, const ReturnBulletEntity *p) { return !sameName(other, p); }

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(dot(v, v));
}

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" s32 ReturnBulletEntity_onHit(ReturnBulletEntity *p, Entity *source, s32 part, const Hit *hit)
{
    ReturnBulletEntityHits *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ((HitWords *)ring->hits)[slot] = *(const HitWords *)hit;
    if (source == p->source)
        return 0;
    Contacts list;
    Handle handle;
    Pair params;
    Event event;
    if (isPlayer((s32)p->target)) {
        p->returned = 1;
        m2c_ee_v4si direction = (m2c_ee_v4si)normalized(horizontal(delta(p->location, (Vec)(s128 &)source->position)));
        if (!isPlayer((s32)source))
            direction = (m2c_ee_v4si)hit->direction;
        (s128 &)p->returnDirection = (s128)direction;
        f32 minCos = p->params->turnMinCosine;
        f32 radius = p->params->turnRadius;
        s32 found = 0;
        Entity *best = 0;
        f32 nearest;
        func_0028552C(&list, (s128)p->location, radius, source, 4);
        /* matching device: set after the call, so that the radius keeps its own register. */
        nearest = radius;
        if (list.active) {
            for (s32 i = 0; i < list.count; i++) {
                Entity *other = list.data[i].target;
                if (differentName(other, p) && !isPlayer((s32)other)) {
                    Vec to = other->position, from = p->location;
                    Vec unit = normalized(delta(to, from));
                    /* matching device: compute the difference again for the distance. */
                    asm("" : "+j"(to));
                    f32 distance = length(delta(to, from));
                    f32 cosine = dot(unit, (Vec)direction) / (length(unit) * length((Vec)direction));
                    if (cosine > minCos && distance < nearest) {
                        nearest = distance;
                        best = other;
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            EntityHandle_assign(&p->target, best);
            p->following = 1;
            p->speed *= p->params->turnSpeedUp;
            Vec aim = normalizedInPlace(delta(func_0020B468(&p->target)->position, p->location));
            p->direction = aim;
            p->time = 0;
        } else {
            p->speed *= p->params->turnSpeedUp;
            (s128 &)p->direction = (s128)direction;
        }

        s128 position = (s128)p->location;
        f32 strength = p->params->scale;
        params = (const Pair &)p->params->turnEffect;
        func_00238C80(&handle, position, &params, direction, strength);
        if (func_001651E4(&handle)) {
            if (func_001651E4((Handle *)p->trail)) {
                *func_0016533C(&p->body) = 0;
                func_0016525C(&p->body, 1);
            }
            *(Handle *)p->trail = handle;
        }
        EntityHandle_assign(&p->source, source);
        func_0044BE94(&list);
    } else {
        Vec v = p->direction;
        event.self = p;
        event.position = (s128 &)p->location;
        Vec velocity = __builtin_mips5900_vmulf(15, v, p->speed, v);
        event.velocity = velocity;
        event.direction = v;
        func_00239494(&p->link, 1, event);
        Entity_kill(p);
    }
    return 1;
}
