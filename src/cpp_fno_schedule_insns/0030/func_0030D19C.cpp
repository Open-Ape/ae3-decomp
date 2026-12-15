/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

struct Pair { int x, y; };
struct State {
    void *table, *owner;
    Pair action;
    void *a, *b;
};
extern const Pair D_007054F8;
extern u8 D_006B0F80[];

extern "C" State *func_0030D19C(void *owner)
{
    State *p = new State;
    p->b = 0;
    p->a = 0;
    Pair action = D_007054F8;
    p->owner = owner;
    p->table = D_006B0F80;
    p->action = action;
    return p;
}
