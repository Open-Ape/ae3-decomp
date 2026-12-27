#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *a, *b;
};
extern const Pair D_007054F8;
extern u8 monkey_CalmDownProcess_vtable[];

/* Creates the process in which a monkey that has escaped brakes, looks around and feels safe again. */
extern "C" State *monkeyProcess_createCalmDown(void *owner)
{
    State *p = new State;
    p->b = 0;
    p->a = 0;
    Pair action = D_007054F8;
    p->owner = owner;
    p->table = monkey_CalmDownProcess_vtable;
    p->action = action;
    return p;
}
