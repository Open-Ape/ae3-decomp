/* matching device: -O2 schedules the products and divisions as in the distance library. */
#include "common.h"

typedef float Vector[4] __attribute__((aligned(16)));
void func_003BD3B0(Vector, const Vector, const Vector);
float func_003BD470(const Vector, const Vector);

static inline f32 difference(f32 a, f32 b, f32 c, f32 d) { return a * b - c * d; }
static inline f32 sum(f32 a, f32 b, f32 c, f32 d) { return a * b + c * d; }

/* Squared distance between a line and a segment. */
f32 func_003C1030(const Vector p, const Vector a, const Vector q, const Vector b, f32 *sOut, f32 *tOut)
{
    Vector delta;
    f32 aa, ab, bb, da, db, dd, det, s, t, distance;
    func_003BD3B0(delta, q, p);
    aa = func_003BD470(a, a);
    ab = func_003BD470(a, b);
    bb = func_003BD470(b, b);
    da = func_003BD470(delta, a);
    dd = func_003BD470(delta, delta);
    det = __builtin_fabsf(difference(aa, bb, ab, ab));
    if (det >= 0.0001f) {
        db = func_003BD470(delta, b);
        t = difference(ab, da, aa, db);
        if (t >= 0.0f) {
            if (t <= det) {
                f32 inverse = 1.0f / det;
                s = difference(bb, da, ab, db) * inverse;
                t *= inverse;
                distance = sum(s, difference(aa, s, ab, t) - (da + da),
                               t, difference(bb, t, ab, s) + (db + db)) + dd;
            } else {
                f32 proj = ab + da;
                t = 1.0f;
                s = proj / aa;
                distance = bb - proj * s + (db + db) + dd;
            }
        } else {
            s = da / aa;
            t = 0.0f;
            distance = dd - da * s;
        }
    } else {
        t = 0.0f;
        s = da / aa;
        distance = dd - da * s;
    }
    if (sOut) *sOut = s;
    if (tOut) *tOut = t;
    return __builtin_fabsf(distance);
}
