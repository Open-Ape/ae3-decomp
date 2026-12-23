#include "common.h"
#include "m2c_ee_packed.h"

extern "C" void Octaword_fromText(void *, const char *);

namespace {
/* Layout inferred from the duplicate check, the five-quadword copy and the damage total. */
struct Hit {
    s128 direction, unk10;
    f32 amount;
    u8 pad24[12];
    s128 kind;
    s64 id;
    u8 pad48[8];
};
struct History {
    Hit entry[8];
    s32 next;
};
struct Name {
    s128 lo, hi;
    Name(const char *text) { Octaword_fromText(this, text); }
};
struct Source {
    u8 pad[0x10];
    Name name;
};
struct Slot { u8 data[0x40]; };
struct Effect { u8 data[0xE0]; };
/* Three fingers, each with its own hit history, effects, shake timer and damage total. */
struct boss_Goliac2 {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[0x8];
    s32 state;
    u8 gap5C[0x84];
    s32 model;
    u8 gapE4[0x8C];
    Slot shake[3];
    u8 gap230[0x100];
    Effect spark[3];
    Effect smoke[3];
    u8 gap870[0x480];
    u8 response[0x80];
    u8 broken[0x1500];
    History hits[3];
    u8 gap2A20[0x410];
    u8 disabled[4];
    f32 damage[3];
};
}

extern "C" {
s32 func_0010F894(s32);
s32 func_002689F8(s32);
Name *func_00285D64(s32, s32);
s32 func_0044BE58(History *, Hit *);
void func_0010CD14(void *);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);
}

static inline bool enabled(boss_Goliac2 *p)
{
    return p->mode < 2;
}

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 same;
    /* matching device: reduce the comparison to a 32-bit flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

static inline bool sameName(Source *source, const Name &name)
{
    /* matching device: compare both packed halves through the owning object. */
    return equal(source->name.lo, name.lo) && equal(source->name.hi, name.hi);
}

static inline bool operator==(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

extern "C" s32 boss_Goliac2_onHit(boss_Goliac2 *p, Source *source, s32 part, Hit *hit)
{
    if (!enabled(p))
        return 0;
    if (p->state == 1 || p->state == 2) {
        if (sameName(source, Name("MissileExp")))
            return 1;
        if (hit->amount == 0.0f)
            return 1;

        s32 finger = 0;
        Name name = *func_00285D64(func_002689F8(func_0010F894(p->model)), part);
        if (name == Name("sensor_fingerR1")) {
            History *ring = &p->hits[0];
            if (func_0044BE58(ring, hit)) {
                /* Read the slot before wrapping the write index. */
                s32 index = p->hits[0].next;
                s32 slot = ring->next;
                p->hits[0].next = index == 7 ? 0 : index + 1;
                ring->entry[slot] = *hit;
                func_0010CD14(&p->spark[0]);
                func_0010CD14(&p->smoke[0]);
                func_0010CD14(p->response);
                func_002464B0(&p->shake[0], func_002460BC(), 1.0f, 1.0f);
            } else {
                return 0;
            }
        } else if (name == Name("sensor_fingerR2")) {
            History *ring = &p->hits[1];
            if (func_0044BE58(ring, hit)) {
                finger = 1;
                s32 index = p->hits[1].next;
                s32 slot = ring->next;
                p->hits[1].next = index == 7 ? 0 : index + 1;
                ring->entry[slot] = *hit;
                func_0010CD14(&p->spark[1]);
                func_0010CD14(&p->smoke[1]);
                func_0010CD14(p->response);
                func_002464B0(&p->shake[1], func_002460BC(), 1.0f, 1.0f);
            } else {
                return 0;
            }
        } else if (name == Name("sensor_fingerR3")) {
            History *ring = &p->hits[2];
            if (func_0044BE58(ring, hit)) {
                finger = 2;
                s32 index = p->hits[2].next;
                s32 slot = ring->next;
                p->hits[2].next = index == 7 ? 0 : index + 1;
                ring->entry[slot] = *hit;
                func_0010CD14(&p->spark[2]);
                func_0010CD14(&p->smoke[2]);
                func_0010CD14(p->response);
                func_002464B0(&p->shake[2], func_002460BC(), 1.0f, 1.0f);
            } else {
                return 0;
            }
        } else {
            return 0;
        }

        /* matching device: add the actor to the scaled index, in that operand order. */
        f32 &damage = ((boss_Goliac2 *)(finger * 4 + (s32)p))->damage[0];
        damage += hit->amount;
        if (damage >= 35.0f && !p->disabled[finger]) {
            p->disabled[finger] = 1;
            func_0010CD14(p->broken);
        }
    }
    return 1;
}
