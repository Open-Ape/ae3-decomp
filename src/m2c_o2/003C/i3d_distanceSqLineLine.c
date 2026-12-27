#include "common.h"

typedef float Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);
float vu0_dotProduct(const Vector, const Vector);

static inline f32 difference(f32 a, f32 b, f32 c, f32 d) { return a * b - c * d; }
static inline f32 sum(f32 a, f32 b, f32 c, f32 d) { return a * b + c * d; }

/* Returns the squared distance between two endless lines, and on request the parameters of the two nearest points. */
f32 i3d_distanceSqLineLine(const Vector p, const Vector a, const Vector q, const Vector b, f32 *sOut, f32 *tOut)
{
    Vector delta;
    f32 aa, ab, bb, da, db, dd, det, s, t, distance;
    vu0_subtractVectors(delta, q, p);
    aa = vu0_dotProduct(a, a);
    ab = vu0_dotProduct(a, b);
    bb = vu0_dotProduct(b, b);
    da = vu0_dotProduct(delta, a);
    dd = vu0_dotProduct(delta, delta);
    t = 0.0f;
    det = __builtin_fabsf(difference(aa, bb, ab, ab));
    if (det >= 0.0001f) {
        f32 inverse = 1.0f / det;
        db = vu0_dotProduct(delta, b);
        s = difference(bb, da, ab, db) * inverse;
        t = difference(ab, da, aa, db) * inverse;
        distance = sum(s, difference(aa, s, ab, t) - (da + da),
                       t, difference(bb, t, ab, s) + (db + db)) + dd;
    } else {
        s = da / aa;
        distance = dd - da * s;
    }
    if (sOut) *sOut = s;
    if (tOut) *tOut = t;
    return __builtin_fabsf(distance);
}
