/* matching device: -fno-strict-aliasing for instruction selection and scheduling */
#include "common.h"

extern "C" char D_006B38D8[];
struct State {
    void *table;
    void *kind;
    s128 x, y;
};

extern "C" State *func_00347A30(const State *src)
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
    p->table = D_006B38D8;
    return p;
}
