#include "common.h"

/* The field names are inferred from the ratio and the completion test. */
/* matching device: -fno-schedule-insns keeps the zero load before the division. */
struct Timer {
    void (**vt)(Timer *, void *, f32);
    f32 duration;
    s32 pad[2];
    f32 elapsed;
};
extern "C" void func_00167918(void *, void *, f32);

extern "C" s32 func_00167A14(Timer *self, void *arg, f32 delta)
{
    f32 zero = 0.f;
    f32 t = self->elapsed / self->duration;
    func_00167918(self, arg, (t >? zero) <? 1.f);
    /* matching device: copy the second argument into a1 before the slot load. */
    register void *forwarded asm("a1");
    __asm__("move %0,%1" : "=r"(forwarded) : "r"(arg));
    self->vt[2](self, forwarded, delta);
    self->elapsed += delta;
    if (self->duration <= self->elapsed)
        return 2;
    return 0;
}
