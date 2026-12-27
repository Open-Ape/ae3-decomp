#include "common.h"
#include "game/entity/SaruCar2Entity.h"

typedef struct { u128 a, b, c; } Res;
typedef struct Clock Clock;
struct Clock {
    struct {
        void *f0[6];
        f32 (*period)(Clock *);
        void (*at)(Clock *, Res *, s32, f32);
    } *vt;
};

/* matching device: cvt.w.s/cvt.s.w helper keeps the truncation in the FPU (EE GCC always goes through a GPR) */
static inline f32 Trunc(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

/* Position on the path of the car at a given time; times beyond the end start again at the beginning. */
u128 SaruCar2Entity_getPathPosition(SaruCar2Entity *self, f32 t)
{
    Clock *c = **(Clock ***)&self->path;
    f32 period = c->vt->period(c);
    Res r;
    u128 out;

    t -= Trunc(t / period) * period;
    c = **(Clock ***)&self->path;
    c->vt->at(c, &r, 0x111, t);
    /* matching device: keep the result in v0 during the stack copy. */
    register u128 result asm("v0") = r.a;
    out = result;
    /* matching device: keep the stack copy and the returned quadword live together. */
    __asm__("" : "+r"(result) : "m"(out));
    return result;
}
