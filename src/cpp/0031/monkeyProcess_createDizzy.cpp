#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *a;
    u8 pad[0x24];
    int b;
    float value;
};
extern Pair D_00706A00;
extern u8 monkey_DizzyProcess_vtable[];

extern "C" State *monkeyProcess_createDizzy(void *owner, float value)
{
    State *p = new State;
    p->a = 0;
    Pair action;
    __builtin_memcpy(&action, &D_00706A00, sizeof(action));
    p->action = action;
    p->table = monkey_DizzyProcess_vtable;
    p->b = 0;
    p->value = value;
    p->owner = owner;
    return p;
}
