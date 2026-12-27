#include "common.h"
#include "game/entity/parts.h"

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

struct Owner {
    u8 pad0[0x40C];
    Targets *targets;
    u8 pad410[0x170];
    s128 origin;
};

extern "C" {
extern s128 D_00711660; /* "monkey" */
extern void *currentPlayer;
const Entry *swingWarning_getArea(s32 index);
s32 AimList_findTargets(Targets *targets, const Query *query, s32 wanted, u8 clear);
Entity *AimTarget_getEntity(Actor *actor);

/* Searches the area of the given table entry and notifies every actor found there. */
void PlayerBody_warnMonkeys(Owner *self, s32 index, s128 direction)
{
    if (index == 0)
        return;

    Targets *targets = self->targets;
    const Entry *entry = swingWarning_getArea(index);
    Query query(self->origin, direction, 8, entry->range, entry->angle, entry->height);
    targets->type = 21;
    AimList_findTargets(targets, &query, -1, 1);
    if (targets->count > 0) {
        for (s32 i = 0; i < targets->count; i++) {
            Entity *entity = AimTarget_getEntity(targets->items[i]);
            MonkeyPart *monkey = (MonkeyPart *)entity->query(D_00711660);
            if (monkey) {
                void *world = currentPlayer;
                monkey->virtual_14(world);
            }
        }
    }
}
}
