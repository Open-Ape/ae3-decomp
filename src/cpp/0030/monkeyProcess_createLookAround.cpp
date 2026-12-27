#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    bool flag;
    float value;
    u8 pad[8];
};
extern const Pair D_007054E8;
extern u8 monkey_LookAroundProcess_vtable[];

/* Creates the process in which a suspicious monkey looks around; the flag leaves out the question mark and allows only
 * one look. */
extern "C" State *monkeyProcess_createLookAround(void *owner, bool flag)
{
    State *p = new State;
    Pair action = D_007054E8;
    p->owner = owner;
    p->flag = flag;
    p->value = -1.0f;
    p->table = monkey_LookAroundProcess_vtable;
    p->action = action;
    return p;
}
