#include "common.h"
#include "mmi.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector scale. */
typedef float Vec __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };

struct Model {
    u8 pad[0x40];
    u128 position;
    u8 gap[0x30];
    u128 scale;
};

/* Each motion keeps the joint slot, the selected entry and an active flag. */
struct Entry { s32 value, other; };
struct Motion {
    u8 pad[0x30];
    Entry entries[1];
    s32 unknown38, index, slot;
    u8 gap[0x12];
    bool active;
};

struct Handler { s32 (**vt)(Handler *, Handler **); };

struct EnemyEntity_default {
    u8 pad[0x30];
    u128 position;
    u8 gap40[0xA4];
    Model *model;
    u8 gapE8[0x5C];
    Handler *handler;
    u8 gap148[0x98];
    Name name;
    u8 gap200[0x30];
    u8 link[0x100];
    u128 scale;
    u8 gap340[8];
    Motion first, second;
    u8 gap3F8[0x708];
    bool reset;
};

extern "C" {
void *entities_find_0020B130(const Name *);
void EntityHandle_assign(void *, void *);
f32 func_00271EB8();
s32 func_00277170(Model *, s32, s32);
}

static inline u128 scaleBy(u128 v, f32 f)
{
    Vec r = __builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v);
    return (u128)r;
}

/* matching device: form the byte offset before adding the table base. */
static inline s32 entryValue(const Entry *entries, s32 index)
{
    const u8 *base = (const u8 *)entries;
    return ((const Entry *)(base + ((u32)index << 3)))->value;
}

/* matching device: load the first half before clearing the result, and form the name's address between the two
   tests. */
static inline bool nameEmpty(const EnemyEntity_default *p, const Name **name)
{
    u128 lo = p->name.lo;
    bool empty = false;
    s32 first = EQ128_ZERO(lo);
    *name = &p->name;
    if (first)
        empty = EQ128_ZERO(p->name.hi);
    return empty;
}

extern "C" void EnemyEntity_default_doPreDraw(EnemyEntity_default *p)
{
    if (p->reset) {
        const Name *name;
        if (!nameEmpty(p, &name))
            EntityHandle_assign(p->link, entities_find_0020B130(name));
    }
    Model *body = p->model;
    u128 scale = p->scale;
    f32 factor = func_00271EB8();
    /* matching device: read each selected index through the motion pointer. */
    const Motion *motion = &p->second;
    body->scale = scaleBy(scale, factor);
    if (p->second.active) {
        s32 slot = p->second.slot;
        func_00277170(p->model, slot, entryValue(p->second.entries, motion->index));
    }
    motion = &p->first;
    if (p->first.active) {
        s32 slot = p->first.slot;
        func_00277170(p->model, slot, entryValue(p->first.entries, motion->index));
    }
    Model *model = p->model;
    if (model)
        p->position = model->position;
    p->handler->vt[76](p->handler, &p->handler);
}
