#include "common.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 a, b;
    Name() : a(0), b(0) {}
};
struct Object {
    Name a, b, c, d;
    s128 origin;
    u8 pad90[0x10];
    Name e;
    s32 count;
    f32 x, y;
    Name f, g;
    f32 time;
};
/* Start values for the settings of a switch that counts: empty names, count and times 0. */
extern "C" void CounterSwitchEntitySettings_construct(Object *p)
{
    f32 zero = 0.0f;
    p->a.a = 0;
    p->a.b = 0;
    p->e = Name();
    p->c = p->a;
    p->b = p->a;
    p->d = p->a;
    p->origin = m2c_ee_vec4_bits(zero, zero, zero, 1.0f);
    p->count = 0;
    p->y = zero;
    p->x = zero;
    p->g = p->a;
    p->f = p->a;
    p->time = zero;
}
