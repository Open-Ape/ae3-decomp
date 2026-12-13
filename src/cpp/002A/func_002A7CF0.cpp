#include "common.h"
extern "C" {
struct T {
    float v, step, target;
    int mode;
    float rate;
    u8 wrap;
};
void func_002A7CF0(T *p)
{
    if (p->mode == 1)
        p->v += (p->target - p->v) * p->rate;
    else if (p->v < p->target) {
        p->v += p->step;
        if (p->target <= p->v)
            p->v = p->wrap ? p->v - p->target : p->target;
    } else if (p->target < p->v)
        p->v = (p->v - p->step) >? p->target;
}
}
