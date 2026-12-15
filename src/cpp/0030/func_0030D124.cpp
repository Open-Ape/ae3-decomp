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
extern u8 D_006B0FA0[];

extern "C" State *func_0030D124(void *owner, bool flag)
{
    State *p = new State;
    Pair action = D_007054E8;
    p->owner = owner;
    p->flag = flag;
    p->value = -1.0f;
    p->table = D_006B0FA0;
    p->action = action;
    return p;
}
