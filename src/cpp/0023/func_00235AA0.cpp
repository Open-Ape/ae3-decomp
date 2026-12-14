// func_00235AA0: sets the five parameters of a wave and its start value: -1 once the angle reaches 2*pi, otherwise
// func_0036DBF4(angle / 2). The flag arrives as an int and is stored as a byte.
#include "common.h"

extern "C" f32 func_0036DBF4(f32);

struct Wave {
    f32 angle;
    f32 value;
    f32 b, c, d;
    u8 flag;
    bool active;
};

extern "C" void func_00235AA0(Wave *w, s32 flag, f32 angle, f32 b, f32 c, f32 d)
{
    w->flag = flag;
    w->b = b;
    w->c = c;
    w->d = d;
    w->active = 1;
    w->angle = angle;
    if (angle >= 6.2831855f) {
        w->value = -1.0f;
    } else {
        w->value = func_0036DBF4(angle * 0.5f);
    }
}
