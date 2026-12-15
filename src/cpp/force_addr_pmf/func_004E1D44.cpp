/* matching device: -fforce-addr for retail instruction order */
#include "common.h"

struct Name {
    s128 a, b;
    Name(int) { a = b = 0; }
};

struct Object {
    u8 pad[0x40];
    int state;
    Name first, second, third;
};

extern "C" void func_004E1D44(Object *p)
{
    p->state = 0;
    p->first = p->second = p->third = Name(0);
}
