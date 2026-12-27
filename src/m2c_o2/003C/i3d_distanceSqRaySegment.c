/* matching device: -O2 schedules the products and divisions as in the distance library. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);
f32 vu0_dotProduct(const Vector, const Vector);

static inline f32 difference(f32 a, f32 b, f32 c, f32 d) { return a * b - c * d; }
static inline f32 sum(f32 a, f32 b, f32 c, f32 d) { return a * b + c * d; }

/* Clamp the projection of the ray origin to the segment. */
static inline f32 originDistance(f32 db, f32 bb, f32 dd, f32 *parameter)
{
    if (db <= 0.0f) {
        *parameter = 0.0f;
        return dd;
    }
    if (db >= bb) {
        *parameter = 1.0f;
        return bb - (db + db) + dd;
    }
    *parameter = db / bb;
    return dd - db * *parameter;
}

/* Squared distance from p + s*a to q + t*b, with s >= 0 and t in [0, 1]. */
f32 i3d_distanceSqRaySegment(const Vector p, const Vector a, const Vector q, const Vector b, f32 *sOut, f32 *tOut)
{
    Vector delta;
    f32 aa, ab, bb, da, db, dd, det, proj, s, t, distance;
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
                if (t <= det) {
                    f32 inverse = 1.0f / det;
                    s *= inverse;
                    t *= inverse;
                    distance = sum(s, difference(aa, s, ab, t) - (da + da),
                                   t, difference(bb, t, ab, s) - (db + db)) + dd;
                } else {
                    t = 1.0f;
                    if (ab <= -da) {
                        s = 0.0f;
                        distance = bb - (db + db) + dd;
                    } else {
                        proj = da + ab;
                        s = proj / aa;
                        distance = bb - proj * s - (db + db) + dd;
                    }
                }
            } else {
                t = 0.0f;
                if (da <= 0.0f) {
                    s = 0.0f;
                    distance = dd;
                } else {
                    s = da / aa;
                    distance = dd - da * s;
                }
            }
        } else if (t <= 0.0f) {
            if (da >= 0.0f) {
                t = 0.0f;
                s = da / aa;
                distance = dd - da * s;
            } else {
                s = 0.0f;
                distance = originDistance(db, bb, dd, &t);
            }
        } else if (t <= det) {
            s = 0.0f;
            distance = originDistance(db, bb, dd, &t);
        } else {
            proj = ab + da;
            if (proj > 0.0f) {
                t = 1.0f;
                s = proj / aa;
                distance = bb - proj * s - (db + db) + dd;
            } else {
                s = 0.0f;
                distance = originDistance(db, bb, dd, &t);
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
    } else {
        f32 last = -vu0_dotProduct(delta, b);
        proj = ab + da;
        t = 1.0f;
        if (proj <= 0.0f) {
            s = 0.0f;
            distance = bb - (last + last) + dd;
        } else {
            s = proj / aa;
            distance = bb - proj * s - (last + last) + dd;
        }
    }
    if (sOut) *sOut = s;
    if (tOut) *tOut = t;
    return __builtin_fabsf(distance);
}
