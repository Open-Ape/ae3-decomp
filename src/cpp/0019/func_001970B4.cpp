#include "common.h"
struct Name { u128 a, b; };
struct State { int unknown; u8 *owner; int a, b; bool valid; int savedA, savedB; Name saved; };
extern "C" int func_001970B4(State *p) {
    if (!p->valid) return 0;
    *(Name *)(p->owner + 0x9A0) = p->saved;
    p->a = p->savedA;
    p->b = p->savedB;
    p->valid = false;
    return 1;
}
