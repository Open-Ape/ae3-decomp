#include "common.h"

/* Adds an angular step in radians and either clamps the result or adjusts it by the opposite bound when it crosses a
 * limit. */
extern "C" f32 cameraEnemy_stepAngle(bool wrap, f32 a, f32 b, f32 lo, f32 hi)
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
