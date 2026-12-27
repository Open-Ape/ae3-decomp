#include "common.h"

struct Name {
    s128 a, b;
    Name() : a(0), b(0) {}
};
struct Params {
    Name key;
    f32 a, b, c, d, e, f, g;
};
/* Sets fog values to their defaults: grey colour 0.5, distances 36 and 150 units, factors 0.3 and 1; called before
 * values are read. */
extern "C" void FogParam_construct(Params *p)
{
    p->key = Name();
    p->c = 0.5f;
    p->b = 0.5f;
    p->a = 0.5f;
    p->d = 36.0f;
    p->e = 150.0f;
    p->f = 0.3f;
    p->g = 1.0f;
}
