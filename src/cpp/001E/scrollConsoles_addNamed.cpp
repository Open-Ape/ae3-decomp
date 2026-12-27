// Builds a parameter block on the stack (name from Octaword_fromText, default values) and passes it to
// scrollConsoles_add. The name temporary must be cleared before the block's own fields for the store order.
#include "common.h"

struct Name { u128 a, b; };
struct Params {
    s32 a;
    Name name;
    s32 b, c, d, e, f, pad;
    u8 g;
    s32 h;
};

extern "C" void Octaword_fromText(Name *self, const char *s) throw();
extern "C" s32 scrollConsoles_add(Params *p) throw();

extern "C" s32 scrollConsoles_addNamed(const char *s)
{
    Params p;
    Name n;

    n.a = 0;
    n.b = 0;
    p.a = 100;
    p.b = 30;
    p.c = 20;
    p.d = 200;
    p.e = 350;
    p.f = 16;
    p.g = 0;
    p.h = 0;
    p.name.a = 0;
    p.name.b = 0;
    Octaword_fromText(&n, s);
    p.name = n;
    return scrollConsoles_add(&p);
}
