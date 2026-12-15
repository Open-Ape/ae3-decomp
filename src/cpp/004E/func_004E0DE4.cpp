#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};
struct T {
    Name e[6];
    int c0;
    bool c4;
};

extern "C" void func_004E0DE4(T *p)
{
    p->e[0] = Name();
    p->e[5] = Name();
    p->e[4] = Name();
    p->e[3] = Name();
    p->e[2] = Name();
    p->e[1] = Name();
    p->c0 = 0;
    p->c4 = false;
}
