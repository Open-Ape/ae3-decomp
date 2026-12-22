#include "common.h"

struct Entry {
    f32 range, angle, height;
};

/* The search volume: a point, a direction and four shape values. */
struct Query {
    const s128 center, direction;
    const s32 mask;
    const f32 range, angle, height;

    Query(s128 c, s128 d, s32 m, f32 r, f32 a, f32 h)
        : center(c), direction(d), mask(m), range(r), angle(a), height(h) {}
};

struct Actor;

struct Targets {
    s32 unk0;
    Actor **items;
    s32 count;
    u8 padC[12];
    s32 type;
};

/* Only the slots called below are known. */
struct Receiver {
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void apply(void *world);
};

struct Registry {
    virtual void unk0();
    virtual void unk4();
    virtual Receiver *find(s128 key);
};

struct Owner {
    u8 pad0[0x40C];
    Targets *targets;
    u8 pad410[0x170];
    s128 origin;
};

extern "C" {
extern s128 D_00711660;
extern void *D_00697CF0;
const Entry *func_003462D4(s32 index);
s32 func_003531A4(Targets *targets, const Query *query, s32 wanted, u8 clear);
Registry *func_00352868(Actor *actor);

/* Searches the area of the given table entry and notifies every actor found there. */
void func_00346380(Owner *self, s32 index, s128 direction)
{
    if (index == 0)
        return;

    Targets *targets = self->targets;
    const Entry *entry = func_003462D4(index);
    Query query(self->origin, direction, 8, entry->range, entry->angle, entry->height);
    targets->type = 21;
    func_003531A4(targets, &query, -1, 1);
    if (targets->count > 0) {
        for (s32 i = 0; i < targets->count; i++) {
            Registry *registry = func_00352868(targets->items[i]);
            Receiver *receiver = registry->find(D_00711660);
            if (receiver) {
                void *world = D_00697CF0;
                receiver->apply(world);
            }
        }
    }
}
}
