#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the field accesses below. */
struct Item {
    u8 pad[0x10];
    s128 position;
    u8 pad20[0x50];
    s32 type;
};
struct Group {
    u8 pad[4];
    Item **items;
    s32 count;
    u8 padC[0x10];
    s32 index;
};
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x3AC];
    Group *group;
    u8 pad410[0x510];
    Vec offset;
};
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[12];
    s128 target;
    u8 pad40[0x30];
    f32 scale;
    u8 pad74[0x10C];
    s32 kind;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* The new W is given as a bit pattern. */
static inline s128 setW(s128 v, s32 w)
{
    s128 hi;
    /* matching device: pack Z beside the new W. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

/* Moves from one vector towards another by a fraction of the distance. */
static inline Vec approach(Vec from, Vec to, f32 rate) { return add(from, scale(sub(to, from), rate)); }

}

extern "C" {
s32 AimTarget_getEntity(void *);
s32 player_getCostume();

/* Eases the view offset of the body towards the current target. */
#ifdef VERSION_SCPS_15096
/* The older function has no result. */
#define FINISHED(result) return
void CatchAction_shiftCamera(Action *self)
#else
#define FINISHED(result) return result
s32 CatchAction_shiftCamera(Action *self)
#endif
{
    Body *body = self->body;
    Group *group = body->group;
    if (!group->count)
        FINISHED(0);
    Item *item = group->items[group->index];
    if (!item)
        FINISHED(0);
    self->target = item->position;
#ifndef VERSION_SCPS_15096
    if (!AimTarget_getEntity(item))
        FINISHED(0);
#endif
    Vec target = (Vec)item->position;
    Vec from = (Vec)setY(body->position, body->height);
    Vec next;
    if (item->type == 1) {
        f32 part = 0.6f, rate = 0.1f;
        s128 lift = m2c_ee_vec4_bits(0.0f, 2.0f, 0.0f, 0.0f);
        if (self->kind == 3) {
            lift = m2c_ee_vec4_bits(0.0f, -5.0f, 0.0f, 0.0f);
            part = 1.0f;
            rate = 0.15f;
        }
        next = approach(body->offset, add(scale(sub(target, from), part), (Vec)lift), rate);
    } else if (item->type == 18) {
        s128 lift = m2c_ee_vec4_bits(0.0f, 4.0f, 0.0f, 0.0f);
        next = approach(body->offset, add(scale(sub(target, from), 0.9f), (Vec)lift), 0.35f);
    } else {
        f32 part = self->scale;
        if (player_getCostume() == 5)
            part = 0.5f;
        Vec delta = scale(sub(target, from), part);
        next = approach(body->offset, (Vec)setY((s128)delta, 8.0f), 0.12f);
    }
    body->offset = (Vec)setW((s128)next, 0);
    FINISHED(1);
}
}
