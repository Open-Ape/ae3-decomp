#include "common.h"

typedef struct { u128 *value; int axis; } Component;

u128 func_00107080(void);
u128 func_001070FC(void);
u128 func_001063EC(u128, u128);
u128 func_0044BD80(u128, int, float);
f32 func_00106E84(u128, u128);

s32 func_00108640(u128 v, f32 limit)
{
    Component a, b;
    u128 p = func_00107080();
    u128 q = func_001063EC(func_001070FC(), v);
    f32 d;
    a.value = &p;
    a.axis = 1;
    p = func_0044BD80(*a.value, a.axis, 0.0f);
    b.value = &q;
    b.axis = 1;
    q = func_0044BD80(*b.value, b.axis, 0.0f);
    d = func_00106E84(p, q);
    if (d < -limit || limit < d) {
        return 0;
    }
    return 1;
}
