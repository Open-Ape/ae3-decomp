#include "common.h"

extern "C" f32 func_0019A96C(bool wrap, f32 a, f32 b, f32 lo, f32 hi)
{
    f32 v = a + b;
    if (wrap) {
        if (v < lo) {
            v += hi;
        }
        if (hi < v) {
            v += lo;
        }
        return v;
    }
    return (v >? lo) <? hi;
}
