#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

struct State {
    int a, b, c;
    Vec p, q;
    char flag;
    Vec x, y, z;
};

/* Makes a joint of the hanging chain with its owner and number, not yet placed, at rest and without a following joint. */
extern "C" void TieEntityJoint_construct(State *s, int a, int c) {
    s->a = a;
    s->c = c;
    s->b = 0;
    s->p = vz;
    s->q = vz;
    s->flag = 0;
    s->z = s->y = s->x = vz;
}
