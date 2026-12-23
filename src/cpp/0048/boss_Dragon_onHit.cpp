#include "common.h"

namespace {
/* Layout inferred from the duplicate check, the five-quadword copy and the damage calculation. */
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
struct Handle { s16 index, generation; };
struct Source { u8 pad[0x124]; Handle handle; };
struct Settings { u8 pad[0x9C]; f32 time; };
struct Part {
    u8 pad[0x174];
    u8 active, pending;
    u8 gap176[6];
    u8 effect[0x14];
    u8 done;
};
struct boss_Dragon {
    u8 pad[0x4C];
    u32 mode;
    u8 gap50[0x8];
    s32 state;
    u8 gap5C[0x1F];
    u8 active;
    f32 delay;
    u8 gap80[0xC];
    f32 time, duration;
    u8 gap94[0x10C];
    Part *first, *second;
    Source *source;
    u8 gap1AC[0x1C14];
    u8 start[0x40];
    u8 gap1E00[0x2C0];
    u8 response[0x40];
    u8 gap2100[0x1C0];
    u8 blocked[0x40];
    u8 gap2300[0x90];
    f32 current, base, maximum;
    u8 gap239C[0x14];
    u8 timer[0x40];
    u8 meter[0x40];
    History hits;
};
}

extern "C" {
extern Settings *D_00631638;
extern s32 D_0064991C;
bool func_00108AB8();
s32 func_0044BE58(History *, Hit *);
void func_001043E8(void *, s32, u8);
void func_0010A590(void *, f32);
void func_0010A71C(void *);
void func_0010CD14(void *);
void func_0010CD9C(void *);
s32 func_001651E4(Handle *);
void func_00165220(Handle *);
void Entity_kill(Source *);
void func_0020C0F8(f32, f32, f32, f32);
void func_00239630(void *);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);
}

static inline bool enabled(boss_Dragon *p)
{
    return p->mode < 2;
}

static inline bool ready(boss_Dragon *p)
{
    return p->active && p->delay <= 0.0f;
}

static inline bool reduce(boss_Dragon *p, f32 amount)
{
    f32 value = p->base - amount;
    if (p->current < value)
        return false;
    p->current = value;
    return true;
}

static inline f32 ratio(boss_Dragon *p)
{
    return p->current / p->maximum;
}

static inline void resetPart(Part *part)
{
    if (part->pending) {
        part->active = 0;
        part->done = 1;
        part->pending = 0;
        func_00239630(part->effect);
    }
}

extern "C" s32 boss_Dragon_onHit(boss_Dragon *p, Source *source, s32 part, Hit *hit)
{
    if (!func_00108AB8())
        return 0;
    if (!enabled(p))
        return 0;
    if (!ready(p))
        return 0;
    History *ring = &p->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    /* Read the slot before wrapping the write index. */
    s32 index = p->hits.next;
    s32 slot = ring->next;
    p->hits.next = index == 7 ? 0 : index + 1;
    ring->entry[slot] = *hit;

    if (part == -1 || (part == 15 && p->state == 6)) {
        Source *old = p->source;
        if (old) {
            Handle *handle = &old->handle;
            if (func_001651E4(handle))
                func_00165220(handle);
            Handle none;
            none.generation = none.index = -1;
            old->handle = none;
            Entity_kill(old);
            p->source = 0;
        }
        f32 amount = hit->amount + 40.0f;
        if (!reduce(p, amount))
            return 2;
        func_002464B0(p->timer, func_002460BC(), 1.0f, 1.0f);
        func_0020C0F8(amount * 0.05f, 3.0f, amount * 0.025f, 0.0f);
        func_0010CD9C(p->start);
        resetPart(p->first);
        resetPart(p->second);
        func_001043E8(p, 8, 1);
        if (ratio(p) <= 0.0f)
            func_001043E8(p, 9, 1);
        p->duration = 0.2f;
        p->time = D_00631638->time;
        func_0010CD14(p->response);
        return 1;
    }

    if (!D_0064991C) {
        func_0010CD14(p->blocked);
        return 2;
    }
    if (!ready(p))
        return 2;
    if (source == p->source)
        return 2;
    f32 amount = hit->amount;
    func_0010A590(p->meter, amount);
    if (!reduce(p, amount))
        return 1;
    func_0020C0F8(amount * 0.035f, 3.0f, amount * 0.025f, 0.0f);
    if (ratio(p) <= 0.0f) {
        func_0010A71C(p->meter);
        func_001043E8(p, 9, 1);
    } else {
        func_0010CD14(p->response);
    }
    return 1;
}
