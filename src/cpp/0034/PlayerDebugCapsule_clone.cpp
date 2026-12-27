#include "common.h"

extern "C" char PlayerDebugCapsule_vtable[];
struct State {
    void *table;
    void *kind;
    u128 x, y;
    float value;
};

extern "C" State *PlayerDebugCapsule_clone(const State *src)
{
    State *p = new State;
    /* matching device: order the scalar and quadword loads during the copy */
    register u128 x asm("$13") = src->x;
    asm("" : "+r"(x));
    p->x = x;
    p->value = src->value;
    void *kind = src->kind;
    p->table = PlayerDebugCapsule_vtable;
    p->y = src->y;
    p->kind = kind;
    return p;
}
