#include "common.h"

/* The two fields copy as a unit. Their float types are inferred from scheduling. */
struct Pair { f32 x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *target;
    void *b;
    u8 pad[0x24];
    bool f3C, f3D;
    int f40, f44;
};
extern Pair D_00707200;
extern u8 D_006B1280[];

extern "C" State *func_003127D8(void *owner, void *target)
{
    State *p = new State;
    p->owner = owner;
    p->target = target;
    Pair action;
    __builtin_memcpy(&action, &D_00707200, sizeof(action));
    p->b = 0;
    p->table = D_006B1280;
    p->action = action;
    p->f3C = false;
    p->f3D = false;
    p->f40 = 0;
    p->f44 = 0;
    return p;
}
