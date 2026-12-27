/*
 * A function of navigation_path.cpp that matches only with -funsafe-math-optimizations: with it the compiler makes one
 * instruction (min.s) of the comparison below.
 */
#include "game/enemies/navigation_path.h"
#include "game/enemies/navigation_math.h"

extern "C" {

static inline Vector pointAt(const CurvePath *path, f32 progress)
{
    return curve_interpolate(&path->points[0], &path->points[1], &path->points[2], &path->points[3], progress);
}

/* The length of the present piece from a progress to its end, as the sum of straight steps of 0.1. */
f32 CurvePath_measure(const CurvePath *self, f32 progress)
{
    Vector last = pointAt(self, progress);
    f32 sum = 0.0f;
    f32 step = 0.1f;
    for (f32 at = progress; at < 1.0f;) {
        at += step;
        if (at > 1.0f)
            at = 1.0f;
        Vector next = pointAt(self, at);
        sum += length(subtract(next, last));
        last = next;
    }
    return sum;
}
}
