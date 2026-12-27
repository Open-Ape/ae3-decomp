/* matching device: -O2 schedules the products and divisions as in the distance library. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);
f32 vu0_dotProduct(const Vector, const Vector);

static inline f32 difference(f32 a, f32 b, f32 c, f32 d) { return a * b - c * d; }
static inline f32 sum(f32 a, f32 b, f32 c, f32 d) { return a * b + c * d; }

/* Squared distance from p + s*a to q + t*b, with s >= 0 and t >= 0. */
f32 i3d_distanceSqRayRay(const Vector p, const Vector a, const Vector q, const Vector b, f32 *sOut, f32 *tOut)
{
    Vector delta;
    f32 aa, ab, bb, da, db, dd, det, s, t, distance;
    vu0_subtractVectors(delta, q, p);
    aa = vu0_dotProduct(a, a);
    ab = vu0_dotProduct(a, b);
    bb = vu0_dotProduct(b, b);
    da = vu0_dotProduct(delta, a);
    dd = vu0_dotProduct(delta, delta);
    det = __builtin_fabsf(difference(aa, bb, ab, ab));
    if (det >= 0.0001f) {
        db = -vu0_dotProduct(delta, b);
        s = sum(bb, da, ab, db);
        t = sum(ab, da, aa, db);
        if (s >= 0.0f) {
            if (t >= 0.0f) {
                f32 inverse = 1.0f / det;
                s *= inverse;
                t *= inverse;
                distance = sum(s, difference(aa, s, ab, t) - (da + da),
                               t, difference(bb, t, ab, s) - (db + db)) + dd;
            } else {
                t = 0.0f;
                if (da < 0.0f) {
                    s = 0.0f;
                    distance = dd;
                } else {
                    s = da / aa;
                    distance = dd - da * s;
                }
            }
        } else if (t >= 0.0f) {
            s = 0.0f;
            if (db < 0.0f) {
                t = 0.0f;
                distance = dd;
            } else {
                t = db / bb;
                distance = dd - db * t;
            }
        } else if (da > 0.0f) {
            t = 0.0f;
            s = da / aa;
            distance = dd - da * s;
        } else {
            s = 0.0f;
            if (db <= 0.0f) {
                t = 0.0f;
                distance = dd;
            } else {
                t = db / bb;
                distance = dd - db * t;
            }
        }
    } else if (ab < 0.0f) {
        t = 0.0f;
        if (da <= 0.0f) {
            s = 0.0f;
            distance = dd;
        } else {
            s = da / aa;
            distance = dd - da * s;
        }
    } else if (da <= 0.0f) {
        db = -vu0_dotProduct(delta, b);
        s = 0.0f;
        t = db / bb;
        distance = dd - db * t;
    } else {
        t = 0.0f;
        s = da / aa;
        distance = dd - da * s;
    }
    if (sOut) *sOut = s;
    if (tOut) *tOut = t;
    return __builtin_fabsf(distance);
}
