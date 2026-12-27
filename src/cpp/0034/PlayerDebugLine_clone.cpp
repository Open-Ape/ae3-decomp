#include "common.h"

extern "C" char PlayerDebugLine_vtable[];
struct State {
    void *table;
    void *kind;
    s128 x, y;
};

extern "C" State *PlayerDebugLine_clone(const State *src)
{
    State *p = new State;
    /* matching device: load both quadwords before the scalar field */
    s128 y = ((const volatile State *)src)->y;
    s128 x = src->x;
    void *kind = ((const volatile State *)src)->kind;
    asm volatile("");
    p->y = y;
    p->kind = kind;
    p->x = x;
    p->table = PlayerDebugLine_vtable;
    return p;
}
