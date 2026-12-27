/*
 * A curve with four points. It stands alone because it matches only with -fno-cse-follow-jumps: the last part calculates the
 * differences again that the tests before it have calculated already.
 */
#include "game/system/curve.h"
#include "game/system/curve_math.h"

extern "C" CurveMatrices curve_matrices[4];

static inline bool isCrowded(u128 a, u128 b, u128 c)
{
    return distanceSquared(a, b) < 1.0f || distanceSquared(b, c) < 1.0f;
}

extern "C" void Curve_setFourPoints(Curve *self, u128 start, u128 second, u128 third, u128 end, s32 flat)
{
    Frame frame;
    if (isCrowded(start, second, third)) {
        Curve_setThreePoints(self, start, third, end, flat);
    } else if (distanceSquared(third, end) < 1.0f) {
        Curve_setThreePoints(self, start, second, end, flat);
    } else {
        self->points[0] = start;
        self->points[1] = second;
        self->points[2] = third;
        self->points[3] = end;
        s32 kind = flat ? CURVE_FOUR_POINTS | CURVE_FLAT : CURVE_FOUR_POINTS;
        self->kind = kind;
        self->matrices = &curve_matrices[kind];
        self->differences[0] = subtract((Floats)second, (Floats)start);
        self->differences[1] = subtract((Floats)third, (Floats)second);
        self->differences[2] = subtract((Floats)end, (Floats)third);
        self->differences[3] = makeVector(0.0f, 0.0f, 0.0f, 0.0f);
        self->position = 0.0f;
        self->known = 0;
    }
}
