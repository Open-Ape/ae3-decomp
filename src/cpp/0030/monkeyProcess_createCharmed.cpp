#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *a, *b;
};
extern const Pair D_00706000;
extern u8 monkey_CharmedProcess_vtable[];

extern "C" State *monkeyProcess_createCharmed(void *owner)
{
    State *p = new State;
    p->b = 0;
    p->a = 0;
    Pair action = D_00706000;
    p->owner = owner;
    p->table = monkey_CharmedProcess_vtable;
    p->action = action;
    return p;
}
