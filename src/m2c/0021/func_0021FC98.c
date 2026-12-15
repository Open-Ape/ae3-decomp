#include "common.h"

typedef struct {
    s32 x0;
    u8 inited;
} Timer;

extern Timer D_00647B98;
extern f32 D_0073B508;
extern void func_0021FC88(void);
extern void func_0038BE60(Timer *, void (*)(void));
extern f32 func_0038BEC8(Timer *, f32, f32, f32);
extern void func_0021F9F4(f32);

void func_0021FC98(void)
{
    Timer *t = &D_00647B98;
    f32 zero;

    if (!t->inited) {
        D_0073B508 = 1.0f;
        t->inited = 1;
    }
    zero = 0.0f;
    if (D_0073B508 <= zero) {
        func_0038BE60(t, func_0021FC88);
        D_0073B508 = zero;
    }
    D_0073B508 = func_0038BEC8(t, D_0073B508, 0.04f, zero);
    func_0021F9F4(zero);
}
