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
typedef int Word4 __attribute__((vector_size(16)));
/* matching device: word vectors keep the name reads after the health store. */
struct Name { Word4 lo, hi; };
struct Settings { u8 pad[0x58]; f32 extra; };
struct Actor {
    u8 pad[0xC];
    Settings *settings;
    void *model;
    u8 pad14[0xC];
    History hits;
    u8 pad2B0[0xD0];
    u8 timer[0x18], state[0x5C];
    f32 health;
    u8 pad3F8[8], effect[0xA0], trigger[0x10];
};
}

extern "C" {
s32 func_0044BE58(History *, Hit *);
s32 func_001807B8(void *);
s32 func_00221668(s32);
extern s32 D_0064991C;
extern Name D_00735340;
const Name *func_00275E34(void *, s32);
s128 func_0017DB40(void *);
void func_0020D244(s128, s128, f32, f32);
void func_00239630(void *);
s32 func_00182FC8(void *, s32);
void func_0017F138(void *, f32);
s32 func_0018B5E8(void *, s32);
}

static inline s32 equal(s128 a, s128 b)
{
    s128 mask = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce four equal words to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool sameName(const Name *n)
{
    return equal((s128)n->lo, (s128)D_00735340.lo) && equal((s128)n->hi, (s128)D_00735340.hi);
}

extern "C" s32 func_001B8954(Actor *p, void *owner, void *source, s32 part, Hit *hit)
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
    if (func_00221668((s32)source) && !D_0064991C)
        return 3;

    const Name *name = func_00275E34(p->model, part);
    f32 amount = hit->amount;
    s128 direction = hit->direction;
    func_0020D244(func_0017DB40(p->effect), direction, amount, 3.0f);
    func_00239630(p->trigger);
    p->health -= hit->amount;
    if (sameName(name))
        p->health -= p->settings->extra;
    if (p->health <= 0.0f) {
        p->health = 0.0f;
        func_00182FC8(owner, 2);
    } else {
        func_0017F138(p->timer, 0.5f);
        func_0018B5E8(p->state, 3);
    }
    return 1;
}
