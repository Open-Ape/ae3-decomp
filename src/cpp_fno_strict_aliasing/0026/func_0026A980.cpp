/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
/* Looks up two names in the table from func_0028A31C and, when both are found, calls func_00269E08 with
   their indices, a zeroed 32-byte option block and arg3. */
#include "common.h"

struct Opt {
    u128 a, b;
    Opt() : a(0), b(0) {}
};

extern "C" {
s32 *func_0028A31C(void);
s32 func_0028A53C(s32 *, const void *);
s32 func_00269E08(s32, s32, s32, const Opt &, s32);

s32 func_0026A980(s32 *self, const void *n1, const void *n2, s32 x)
{
    s32 *t = func_0028A31C();
    s32 i = func_0028A53C(t, n1);
    s32 j = func_0028A53C(t, n2);
    s32 r = 0;
    if ((i | j) >= 0) {
        r = func_00269E08(*self, i, j, Opt(), x);
    }
    return r;
}
}
