#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    char pad[0x50];
    int *list;
    int count;
} Table;
typedef struct {
    void *vt;
    char *actor;
    State state;
    char pad[0x10];
    Table *table;
} Action;

extern const State monkey_RouteProcess_Step_GoToPoint;
extern char gameRandom[];
void senses_setHides(void *, int);
int Random_int(void *, int, int);
int monkeyProcess_update(void *, int);

/* Last step at a point of a route: picks one of the linked following points at random; without one the route ends. */
int monkey_RouteProcess_chooseNextPoint(Action *p, int arg)
{
    Table *t;
    State copy, next;
    senses_setHides(*(void **)(p->actor + 0x20), 0);
    t = p->table;
    if (t->count) {
        p->table = (Table *)t->list[Random_int(gameRandom, 0, t->count)];
    } else {
        p->table = 0;
    }
    next = monkey_RouteProcess_Step_GoToPoint;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return monkeyProcess_update(p, arg);
}
