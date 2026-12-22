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
struct Settings { u8 pad[0x24]; f32 threshold; };
struct Actor {
    u8 gap[0x1C];
    Settings *settings;
    u8 gap20[8];
    void *model;
    u8 gap2C[0x54];
    History hits;
    Hit last;
    u8 gap360[0x244];
    u8 timer[0x6C], state[0x40], reaction[0x14];
    void *source;
    u8 gap668[0x6C];
    f32 health, total;
    u8 gap6DC[0x94];
    u8 first[0xA0], trigger1[0x30], second[0xA0], trigger2[0xE0];
    u8 child[0x530], owner[0x10];
};
}

extern "C" {
/* matching device: the matched definition takes the history as an integer address. */
s32 func_0044BE58(History *, Hit *);
s32 func_001807B8(void *);
s32 func_00221668(s32);
s32 func_00275E14(void *);
s32 func_001B8954(void *, void *, void *, s32, Hit *);
/* matching device: the matched definition takes the object as an integer address. */
s32 func_00339208(void *);
const Name *func_00275E34(void *, s32);
s32 func_00207F84();
s32 func_002216C0(void *);
extern s32 D_0064991C, D_0063F588[];
extern const Name D_00735360, D_00735380, D_006D55B0, D_006D55D0;
void func_001B35E4(const Name *, s128, f32);
s32 func_0018B5E8(void *, s32);
s32 func_00180CD4(void *, s32);
/* matching device: the matched definition returns an integer, which is unused here. */
void func_00180A5C(void *, s32);
s128 func_0017DB40(void *);
void func_0020D244(s128, s128, f32, f32);
void func_00239630(void *);
s32 func_004C43BC(f32);
}

static inline s32 equal(s128 a, s128 b)
{
    s32 result;
    /* matching device: compare both packed halves of the name. */
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline bool sameName(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}

/* Reaction number for a damage amount. */
static inline s32 pick(f32 x) { return D_0063F588[func_004C43BC(x)]; }

extern "C" s32 func_001B3FE0(Actor *p, void *owner, void *source, s32 part, Hit *hit)
{
    s32 count = func_00275E14(p->model);
    if (part >= count)
        return func_001B8954(p->child, p->owner, source, part - count, hit);
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;
    if (!func_001807B8(source))
        return 0;
    if (func_00339208(source))
        return 0;

    const Name *key = func_00275E34(p->model, part);
    s32 first = sameName(*key, D_00735360);
    /* matching device: without the pin the flag inherits v0 from the name pointer. */
    register s32 second asm("t7") = sameName(*key, D_00735380);
    s32 weak = first || second;
    Name name;
    if (!weak && !func_00207F84() &&
        (func_00221668((s32)source) || func_002216C0(source)) && !D_0064991C) {
        s128 position = hit->position;
        name = D_006D55B0;
        func_001B35E4(&name, position, 1.0f);
        return 3;
    }
    func_0018B5E8(p->state, 1);
    p->health -= hit->amount;
    p->total += hit->amount;
    if (p->total >= p->settings->threshold && p->health > 0.0f) {
        /* Each branch keeps its own copy; the compiler merges the common tail. */
        if (weak) {
            if (func_00180CD4(owner, 8)) {
                func_00180A5C(p->reaction, 2);
                p->total = 0.0f;
                return 1;
            }
        } else {
            if (func_00180CD4(owner, 1)) {
                func_00180A5C(p->reaction, 2);
                p->total = 0.0f;
                return 1;
            }
        }
    }
    if (p->health <= 0.0f) {
        p->health = 0.0f;
        func_00180CD4(owner, 5);
        return 1;
    }

    p->last = *hit;
    if (weak) {
        s128 effect = func_0017DB40(first ? p->first : p->second);
        func_0020D244(effect, hit->direction, hit->amount, 2.0f);
        func_00239630(p->trigger1);
        func_00239630(p->trigger2);
        func_0018B5E8(p->timer, 1);
    } else {
        s128 position = hit->position;
        name = D_006D55D0;
        func_001B35E4(&name, position, 1.0f);
    }
    p->source = source;
    func_00180A5C(p->reaction, pick(hit->amount));
    return 1;
}
