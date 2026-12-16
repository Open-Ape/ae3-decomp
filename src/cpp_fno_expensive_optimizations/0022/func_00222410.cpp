/* matching device: -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "common.h"

struct S_00222410 {
    s32 a;
    s32 b;
};

struct Fader_00222410;
struct Sw_00222410;
extern Fader_00222410 *D_006A3318;
extern Sw_00222410 *D_006AE47C;

extern "C" void func_002ABCA0(Fader_00222410 *p, f32 x, f32 y);
extern "C" void func_002AFBB0(Sw_00222410 *p, bool on);

extern "C" void func_00222410(S_00222410 *p)
{
    if (p->a > 0) {
        if (--p->a == 0) {
            func_002ABCA0(D_006A3318, 0.0f, 0.08f);
        }
    }
    if (p->b > 0) {
        p->b--;
    }
    func_002AFBB0(D_006AE47C, p->b > 0);
}
