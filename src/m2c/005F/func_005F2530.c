#include "common.h"

int func_0037A8AC(void *);
void Timer_set(f32 *, f32);

void func_005F2530(f32 *p, void *obj)
{
    f32 tmp[4];
    if (func_0037A8AC(obj)) {
        Timer_set(tmp, 0.0f);
        p[2] = tmp[0];
    }
}
