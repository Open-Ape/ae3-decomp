/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *a, *b;
};
extern const Pair D_00706000;
extern u8 D_006B1020[];

extern "C" State *func_0030EB9C(void *owner)
{
    State *p = new State;
    p->b = 0;
    p->a = 0;
    Pair action = D_00706000;
    p->owner = owner;
    p->table = D_006B1020;
    p->action = action;
    return p;
}
