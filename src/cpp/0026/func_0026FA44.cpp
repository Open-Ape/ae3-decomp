#include "common.h"

struct Gauge {
    u8 pad[0x18];
    f32 value;
};

extern "C" void func_0026FA44(Gauge *self)
{
    /* matching device: keep zero and the incremented value in separate FPU registers. */
    f32 z = 0.0f;
    register f32 x asm("$f2") = self->value + 100.0f;
    __asm__("" : "+f"(z), "+f"(x));
    __asm__("max.s %0,%1,%2" : "=f"(z) : "f"(x), "0"(z));
    self->value = z <? 1100.0f;
}
