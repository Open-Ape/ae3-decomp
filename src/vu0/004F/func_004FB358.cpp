// func_004FB358: a hit on a homing shot. The hit is added to the history; then the shot either turns to the nearest
// target in front of it, with an effect in the new direction, or sends its last message and removes itself.
// Field names are inferred from their use.
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"
#include "common.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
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
struct Handle { u16 index, generation; };
struct Target { u8 pad[0x10]; Name name; s128 position; };
struct Contact { Target *target; s32 part; };
struct Contacts { Contact *data; s32 count; u8 active; u8 pad[7]; };
struct Pair { f32 limits[8]; } __attribute__((aligned(16)));
struct Settings {
    u8 pad[0x140];
    Pair effect;
    u8 gap160[0xA4];
    f32 scale, minCos, radius;
    u8 gap210[0xC];
    f32 strength;
};
struct Actor {
    u8 gap[0x10];
    Name name;
    u8 gap30[0x28];
    /* matching device: bool flags, unlike bytes, do not alias the 128-bit fields around them. */
    bool active;
    u8 gap59[7];
    s128 incoming;
    s128 position;
    u8 gap80[0x10];
    s128 direction;
    f32 speed;
    s32 fieldA4, age;
    bool locked;
    u8 gapAD[3];
    Target *source;
    s32 fieldB4;
    Target *target;
    s32 fieldBC;
    History hits;
    Settings *settings;
    u8 gap354[4], queue[0x24];
    s32 group;
    Handle handle;
};
struct Event { Actor *self; s128 position; Vec velocity, direction; };
}

/* matching device: func_00238C80 takes the direction as four words here and as a 128-bit integer in its own file. */
extern "C" {
s32 func_0044BE58(History *, Hit *);
s32 func_00221668(s32);
void func_0028552C(Contacts *, s128, Target *, u8, f32);
void func_0020B3F4(Target **, Target *);
Target *func_0020B468(Target **);
s32 func_00238C80(void *, s128, Pair *, m2c_ee_v4si, f32);
s32 func_001651E4(void *);
s32 *func_0016533C(void *);
void func_0016525C(void *, s32);
void func_0044BE94(Contacts *);
void func_00239494(void *, u32, Event);
void func_0020AF68(Actor *);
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

static inline bool sameName(const Target *other, const Actor *p)
{
    return equal(other->name.lo, p->name.lo) && equal(other->name.hi, p->name.hi);
}
static inline bool differentName(const Target *other, const Actor *p) { return !sameName(other, p); }

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(dot(v, v));
}

extern "C" s32 func_004FB358(Actor *p, Target *source, s32 part, Hit *hit)
{
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (source == p->source)
        return 0;
    Contacts list;
    Handle handle;
    Pair params;
    Event event;
    if (func_00221668((s32)p->target)) {
        p->active = 1;
        m2c_ee_v4si direction = (m2c_ee_v4si)normalized(horizontal(delta((Vec)p->position, (Vec)source->position)));
        if (!func_00221668((s32)source))
            direction = (m2c_ee_v4si)hit->direction;
        p->incoming = (s128)direction;
        f32 minCos = p->settings->minCos;
        f32 radius = p->settings->radius;
        s32 found = 0;
        Target *best = 0;
        f32 nearest;
        func_0028552C(&list, p->position, source, 4, radius);
        /* matching device: set after the call, so that the radius keeps its own register. */
        nearest = radius;
        if (list.active) {
            for (s32 i = 0; i < list.count; i++) {
                Target *other = list.data[i].target;
                if (differentName(other, p) && !func_00221668((s32)other)) {
                    Vec to = (Vec)other->position, from = (Vec)p->position;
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
            func_0020B3F4(&p->target, best);
            p->locked = 1;
            p->speed *= p->settings->scale;
            Vec aim = normalizedInPlace(delta((Vec)func_0020B468(&p->target)->position, (Vec)p->position));
            p->direction = (s128)aim;
            p->age = 0;
        } else {
            p->speed *= p->settings->scale;
            p->direction = (s128)direction;
        }

        s128 position = p->position;
        f32 strength = p->settings->strength;
        params = p->settings->effect;
        func_00238C80(&handle, position, &params, direction, strength);
        if (func_001651E4(&handle)) {
            if (func_001651E4(&p->handle)) {
                *func_0016533C(&p->group) = 0;
                func_0016525C(&p->group, 1);
            }
            p->handle = handle;
        }
        func_0020B3F4(&p->source, source);
        func_0044BE94(&list);
    } else {
        Vec v = (Vec)p->direction;
        event.self = p;
        event.position = p->position;
        Vec velocity = __builtin_mips5900_vmulf(15, v, p->speed, v);
        event.velocity = velocity;
        event.direction = v;
        func_00239494(p->queue, 1, event);
        func_0020AF68(p);
    }
    return 1;
}
