#include "common.h"

extern "C" char D_006B38C8[];
struct State {
    void *table;
    void * kind;
    u128 x, y;
    float value;
};

extern "C" State *func_00347B08(const State *src)
{
    State *p = new State;
    /* matching device: order the scalar and quadword loads during the copy */
    register u128 x asm("$13") = src->x;
    asm("" : "+r"(x));
    p->x = x;
    p->value = src->value;
    void * kind = src->kind;
    p->table = D_006B38C8;
    p->y = src->y;
    p->kind = kind;
    return p;
}
