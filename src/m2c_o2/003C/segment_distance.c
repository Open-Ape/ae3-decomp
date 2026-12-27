/* matching device: -O2 lays out the region switch as in the distance library. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));

/* matching device: VU0 subtraction uses all four lanes. */
static inline void sub(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyzw $vf6, $vf4, $vf5\n\t"
        "sqc2 $vf6, 0(%0)"
        : : "r"(out), "r"(a), "r"(b) : "memory");
}

/* matching device: reduce XYZ on VU0 and transfer X through v0. */
static inline f32 dot(const Vector a, const Vector b)
{
    f32 result;
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf6, $vf4, $vf5\n\t"
        "vaddy.x $vf6, $vf6, $vf6y\n\t"
        "vaddz.x $vf6, $vf6, $vf6z\n\t"
        "qmfc2 $2, $vf6\n\t"
        "mtc1 $2, %0"
        : "=f"(result) : "r"(a), "r"(b) : "$2", "memory");
    return result;
}

/* Squared distance from p + s*a to q + t*b, with s and t in [0, 1]. The
 * unclamped solution selects one of nine regions of the parameter square. */
f32 i3d_distanceSqSegmentSegment(const Vector p, const Vector a, const Vector q, const Vector b, f32 *sOut, f32 *tOut)
{
    Vector delta;
    f32 aa, ab, bb, da, db, dd, det, proj, s, t, distance;
    s32 region;

    distance = 0.0f;
    sub(delta, q, p);
    aa = dot(a, a);
    ab = dot(a, b);
    bb = dot(b, b);
    da = dot(delta, a);
    dd = dot(delta, delta);
    det = __builtin_fabsf(aa * bb - ab * ab);
    if (det >= 0.0001f) {
        db = -dot(delta, b);
        s = bb * da + ab * db;
        t = aa * db + ab * da;
        if (s >= 0.0f) {
            if (s <= det) {
                if (t >= 0.0f)
                    region = t <= det ? 0 : 3;
                else
                    region = 7;
            } else {
                if (t >= 0.0f)
                    region = t <= det ? 1 : 2;
                else
                    region = 8;
            }
        } else {
            if (t >= 0.0f)
                region = t <= det ? 5 : 4;
            else
                region = 6;
        }
        while (region >= 0) {
            switch (region) {
            case 0: {
                f32 inverse = 1.0f / det;
                s *= inverse;
                t *= inverse;
                distance = s * (aa * s - ab * t - 2.0f * da) + t * (bb * t - ab * s - 2.0f * db) + dd;
                region = -1;
                break;
            }
            case 1:
            edge1:
                proj = ab + db;
                s = 1.0f;
                if (proj <= 0.0f) {
                    t = 0.0f;
                    distance = aa - 2.0f * da + dd;
                } else if (proj >= bb) {
                    t = 1.0f;
                    distance = aa + bb + dd - 2.0f * (proj + da);
                } else {
                    t = proj / bb;
                    distance = aa - proj * t - 2.0f * da + dd;
                }
                region = -1;
                break;
            case 2:
                proj = ab + da;
                if (proj < aa) {
                    t = 1.0f;
                    if (proj <= 0.0f) {
                        s = 0.0f;
                        distance = bb - 2.0f * db + dd;
                    } else {
                        s = proj / aa;
                        distance = bb - proj * s - 2.0f * db + dd;
                    }
                    region = -1;
                } else {
                    goto edge1;
                }
                break;
            case 3:
                proj = ab + da;
                t = 1.0f;
                /* matching device: the nested test keeps the clamped branch last. */
                if (!(proj <= 0.0f)) {
                    if (proj >= aa) {
                        s = 1.0f;
                        distance = aa + bb + dd - 2.0f * (proj + db);
                    } else {
                        s = proj / aa;
                        distance = bb - proj * s - 2.0f * db + dd;
                    }
                } else {
                    s = 0.0f;
                    distance = bb - 2.0f * db + dd;
                }
                region = -1;
                break;
            case 4:
                proj = ab + da;
                if (proj >= 0.0f) {
                    t = 1.0f;
                    if (proj >= aa) {
                        s = 1.0f;
                        distance = aa + bb + dd - 2.0f * (proj + db);
                    } else {
                        s = proj / aa;
                        distance = bb - proj * s - 2.0f * db + dd;
                    }
                    region = -1;
                    break;
                }
                /* Otherwise the minimum lies on the s = 0 edge. */
            case 5:
                s = 0.0f;
                if (db <= 0.0f) {
                    t = 0.0f;
                    distance = dd;
                } else if (db >= bb) {
                    t = 1.0f;
                    distance = bb - 2.0f * db + dd;
                } else {
                    t = db / bb;
                    distance = dd - db * t;
                }
                region = -1;
                break;
            case 6:
                if (da >= 0.0f) {
                    t = 0.0f;
                    if (da >= aa) {
                        s = 1.0f;
                        distance = aa - 2.0f * da + dd;
                    } else {
                        s = da / aa;
                        distance = dd - da * s;
                    }
                    region = -1;
                } else {
                    region = 5;
                }
                break;
            case 7:
                t = 0.0f;
                if (da <= 0.0f) {
                    s = 0.0f;
                    distance = dd;
                } else if (da >= aa) {
                    s = 1.0f;
                    distance = aa - 2.0f * da + dd;
                } else {
                    s = da / aa;
                    distance = dd - da * s;
                }
                region = -1;
                break;
            case 8:
                if (da < aa) {
                    t = 0.0f;
                    if (da <= 0.0f) {
                        s = 0.0f;
                        distance = dd;
                    } else {
                        s = da / aa;
                        distance = dd - da * s;
                    }
                    region = -1;
                } else {
                    region = 1;
                }
                break;
            }
        }
    } else if (ab <= 0.0f) {
        if (da < 0.0f) {
            s = 0.0f;
            t = 0.0f;
            distance = dd;
        } else if (da <= aa) {
            t = 0.0f;
            s = da / aa;
            distance = dd - da * s;
        } else {
            db = -dot(delta, b);
            s = 1.0f;
            proj = aa - da;
            if (proj <= ab) {
                t = 1.0f;
                distance = aa + bb + dd - 2.0f * (ab + da + db);
            } else {
                t = proj / ab;
                distance = aa - 2.0f * da + dd + t * (bb * t - 2.0f * (ab + db));
            }
        }
    } else {
        if (da >= aa) {
            s = 1.0f;
            t = 0.0f;
            distance = aa - 2.0f * da + dd;
        } else if (da >= 0.0f) {
            t = 0.0f;
            s = da / aa;
            distance = dd - da * s;
        } else {
            db = -dot(delta, b);
            s = 0.0f;
            if (ab <= -da) {
                t = 1.0f;
                distance = bb - 2.0f * db + dd;
            } else {
                t = -da / ab;
                distance = dd + t * (bb * t - 2.0f * db);
            }
        }
    }
    if (sOut) *sOut = s;
    if (tOut) *tOut = t;
    return __builtin_fabsf(distance);
}
