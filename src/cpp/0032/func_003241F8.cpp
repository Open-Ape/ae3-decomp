#include "common.h"

struct Gauge {
    u8 pad[0x18];
    f32 value;
    f32 flash;
};

extern "C" f32 func_00324184(void);
extern "C" void func_003241C0(Gauge *);

extern "C" void func_003241F8(Gauge *g, f32 add)
{
    /* matching device: keep v in $f20 across its uses. */
    register f32 v asm("$f20") = g->value + add;
    __asm__("" : : "f"(v));
    f32 max = func_00324184();
    f32 z = 0.0f;
    f32 over = (v - max) >? z;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+f"(v), "+f"(over));

    /* matching device: keep the clamp together after the overflow comparison. */
    asm("max.s %0,%0,%1\n\tmin.s %0,%0,%2" : "+&f"(v) : "f"(z), "f"(max));
    g->value = v;
    if (z < over)
        g->flash = 3.0f;
    func_003241C0(g);
}
