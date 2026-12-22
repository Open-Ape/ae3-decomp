#include "common.h"

extern f32 D_0063D760;
extern f32 D_0063D764;
extern f32 D_0063D768;

void func_00168B04(f32 fparg0, f32 fparg1)
{
    if (fparg0 != 0.0f) {
        D_0063D760 = 0.5f;
        D_0063D764 = fparg0 + fparg0;
        D_0063D768 = fparg1;
    }
}
