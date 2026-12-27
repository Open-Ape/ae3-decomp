#include "common.h"
#include "game/entity/parts.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    char pad[0xC];
    int f14;
    char pad2[0x18];
    State state;
} Action;

extern const State monkey_MgsProcess_Step_Patrol;
extern u128 D_00707D00; /* "monkey_ride" */
Entity *monkeyRide_reserveNearest(u128, int);
int monkeyProcess_update(void *, int);

/* First step of a guard that shall ride: it boards the nearest free vehicle and this monkey ends; without a free one
 * it goes on patrol. */
int monkey_MgsProcess_ride(Action *p, int arg)
{
    char *actor = p->actor;
    Entity *o = monkeyRide_reserveNearest(*(u128 *)(*(char **)(actor + 0x14) + 0x40), p->f14);
    if (o) {
        MonkeyRidePart *r = o->vtable->query(o, D_00707D00);
        r->vtable->board(r, *(char **)(actor + 4) + 0x10, *(char **)(actor + 8) + 0x20);
        return 2;
    } else {
        State copy, next;
        next = monkey_MgsProcess_Step_Patrol;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
}
