#include "common.h"

extern "C" f32 func_003A6694(f32 *p)
{
    f32 x = *p;
    if (x > 4.5f) {
        f32 a = 5.0f - x;
        return ((a + a) >? 0.0f) <? 1.0f;
    }
    return 1.0f;
}
