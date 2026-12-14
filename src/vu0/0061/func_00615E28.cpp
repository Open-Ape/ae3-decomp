#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

struct State {
    int a, b, c;
    Vec p, q;
    char flag;
    Vec x, y, z;
};

extern "C" void func_00615E28(State *s, int a, int c) {
    s->a = a;
    s->c = c;
    s->b = 0;
    s->p = vz;
    s->q = vz;
    s->flag = 0;
    s->z = s->y = s->x = vz;
}
