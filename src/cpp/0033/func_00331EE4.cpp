#include "common.h"

typedef f32 (*CB)(f32);
struct S { f32 f0, f4; CB f8; u8 pad[4]; f32 f10, f14, f18; };
extern "C" f32 func_00331E8C(S *, f32, f32);
extern "C" f32 func_0057F63C(f32);

/* matching device: use a separate FPR for the minimum. */
static inline f32 MinS(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" void func_00331EE4(S *p, CB cb, f32 t, f32 duration)
{
    CB c = func_0057F63C;
    if (cb) {
        c = cb;
    }
    f32 r = func_00331E8C(p, t, duration);
    f32 q = p->f10;
    f32 m = MinS(0.0f, r);
    p->f8 = c;
    p->f18 = t;
    p->f0 = m;
    p->f4 = r;
    p->f14 = q;
}
