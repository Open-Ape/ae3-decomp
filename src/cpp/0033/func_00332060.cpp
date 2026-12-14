#include "common.h"

extern f32 D_00635488;
extern "C" f32 func_00331F48(f32 *, f32);

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" f32 func_00332060(f32 *self)
{
    self[0] = Min(self[0] + D_00635488, self[1]);
    f32 old = self[4];
    self[4] = func_00331F48(self, self[0]);
    return self[4] - old;
}
