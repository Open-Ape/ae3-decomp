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

/* Start values for the monkey that a generator creates: route number 0, no names for its behaviour. */
extern "C" void GeneratorMonkeySettings_construct(Object *p)
{
    p->state = 0;
    p->first = p->second = p->third = Name(0);
}
