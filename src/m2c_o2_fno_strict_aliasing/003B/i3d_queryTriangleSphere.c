#include "common.h"

/* matching device: -O2 -G0 -fno-strict-aliasing for whole-vector copies and the VU0 loops. */
typedef f32 Vector[4] __attribute__((aligned(16)));
typedef struct { Vector lanes; } Block;

/* Callback and vector layouts inferred from the neighboring sweep tests. */
typedef struct Contact Contact;
struct Contact {
    u8 unknown[16];
    s32 (*report)(Contact *, u32, const u16 *, const Vector *, const Vector, const Vector);
};

void vu0_copyVector(Vector out, const Vector in);
void vu0_addVectors(Vector out, const Vector a, const Vector b);
f32 i3d_distanceSqPointPoint(const Vector a, const Vector b);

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

/* matching device: scale by the X component transferred through t0. */
static inline void scale(Vector out, const Vector in, f32 factor)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyzw $vf6, $vf4, $vf5x\n\t"
        "sqc2 $vf6, 0(%0)"
        : : "r"(out), "r"(in), "f"(factor) : "$8", "memory");
}

/* matching device: the VU0 outer product clears W and uses the accumulator. */
static inline void cross(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.w $vf6, $vf0, $vf0\n\t"
        "vopmula.xyz ACC, $vf4, $vf5\n\t"
        "vopmsub.xyz $vf6, $vf5, $vf4\n\t"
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

static inline void copy(Vector dst, const Vector src)
{
    *(Block *)dst = *(const Block *)src;
}

/* matching device: keep the indexed loads and trapping address adds in the
 * original VU0 input registers. The early t0 output and normal input
 * order the register saves. The three edges are AB, BC and CA. */
static inline void triangle(const Vector sphere, const u16 *indices, const Vector *vertices,
                            Vector normal, Vector *edges, Vector *offsets)
{
    register u32 tmp0 asm("t0");
    __asm__ volatile(
        "lhu %0,0(%1)\n\t"
        "lhu $9,2(%1)\n\t"
        "lhu $10,4(%1)\n\t"
        "sll %0,%0,4\n\t"
        "sll $9,$9,4\n\t"
        "sll $10,$10,4\n\t"
        "add %0,%0,%2\n\t"
        "add $9,$9,%2\n\t"
        "add $10,$10,%2\n\t"
        "lqc2 $vf11,0(%0)\n\t"
        "lqc2 $vf12,0($9)\n\t"
        "lqc2 $vf13,0($10)\n\t"
        "lqc2 $vf14,0(%3)"
        : "=&r"(tmp0)
        : "r"(indices), "r"(vertices), "r"(sphere), "r"(normal)
        : "$9", "$10", "memory");

    /* matching device: form the offsets during the reciprocal square root. */
    __asm__ volatile(
        "vsub.xyz $vf1,$vf12,$vf11\n\t"
        "vsub.xyz $vf2,$vf13,$vf12\n\t"
        "vopmula.xyz ACC,$vf1,$vf2\n\t"
        "vopmsub.xyz $vf15,$vf2,$vf1\n\t"
        "vsub.xyz $vf3,$vf11,$vf13\n\t"
        "vmul.xyz $vf10,$vf15,$vf15\n\t"
        "vaddy.x $vf10,$vf10,$vf10y\n\t"
        "vaddz.x $vf10,$vf10,$vf10z\n\t"
        "vrsqrt Q,$vf0w,$vf10x\n\t"
        "vsub.xyzw $vf4,$vf14,$vf11\n\t"
        "vsub.xyzw $vf5,$vf14,$vf12\n\t"
        "vsub.xyzw $vf6,$vf14,$vf13\n\t"
        "sqc2 $vf1,0(%0)\n\t"
        "sqc2 $vf2,16(%0)\n\t"
        "sqc2 $vf3,32(%0)"
        : : "r"(edges) : "memory");

    /* matching device: interleave both XYZ dot products and put the
     * signed distance from the plane in the normal's fourth lane. */
    __asm__ volatile(
        "vwaitq\n\t"
        "vmulq.xyzw $vf15,$vf15,Q\n\t"
        "vmul.xyzw $vf13,$vf15,$vf14\n\t"
        "vmul.xyzw $vf14,$vf15,$vf11\n\t"
        "vaddy.x $vf13,$vf13,$vf13y\n\t"
        "vaddy.x $vf14,$vf14,$vf14y\n\t"
        "vaddz.x $vf13,$vf13,$vf13z\n\t"
        "vaddz.x $vf14,$vf14,$vf14z\n\t"
        "vsub.x $vf13,$vf13,$vf14\n\t"
        "sqc2 $vf4,0(%0)\n\t"
        "sqc2 $vf5,16(%0)\n\t"
        "vmulx.w $vf15,$vf0,$vf13x\n\t"
        "sqc2 $vf6,32(%0)\n\t"
        "sqc2 $vf15,0(%1)"
        : : "r"(offsets), "r"(normal) : "memory");
}

/* Tests one triangle of a model against a sphere that does not move and reports the nearest point of the triangle to
 * the callback. */
s32 i3d_queryTriangleSphere(const Vector sphere, const u16 *indices, const Vector *vertices,
                  Contact *contact, u32 id, u8 both)
{
    Vector normal, point, edges[3], offsets[3], side, candidate;
    f32 distance, radius, depth;
    s32 i;
    /* matching device: preserve the byte flag in t7 across the VU0 setup. */
    register u8 twoSided asm("t7") = both;

    triangle(sphere, indices, vertices, normal, edges, offsets);
    /* matching device: keep the miss value in t6 for both plane tests. */
    register s32 result asm("t6") = 0;
    radius = sphere[3];
    distance = normal[3];
    if (distance < -radius)
        goto done;
    if (!twoSided ? distance > 0.0f : distance > radius)
        goto done;

    depth = -distance;
    for (i = 0; i < 3; i++) {
        cross(side, edges[i], normal);
        if (dot(side, offsets[i]) >= 0.0f)
            break;
    }

    if (i == 3) {
        scale(point, normal, distance);
        sub(point, sphere, point);
        /* matching device: compute the absolute value in f0 before testing the radius. */
        register f32 separation asm("$f0") = __builtin_fabsf(distance);
        if (sphere[3] == 0.0f)
            point[3] = 0.0f;
        else
            point[3] = separation / sphere[3];
        id = (id << 16) + 3;
    } else {
        f32 radius2 = sphere[3] * sphere[3];
        f32 best = radius2;
        s32 feature = -1;

        for (i = 0; i < 3; i++) {
            f32 along = dot(offsets[i], edges[i]);
            f32 d2;
            s32 kind;
            if (along <= 0.0f) {
                kind = 0;
                copy(candidate, vertices[indices[i]]);
            } else {
                f32 length2 = dot(edges[i], edges[i]);
                if (length2 == 0.0f)
                    continue;
                if (length2 <= along) {
                    /* The endpoint index wraps at two even though the loop visits three edges. */
                    vu0_copyVector(candidate, vertices[indices[(i + 1) % 2]]);
                    kind = 0;
                } else {
                    scale(candidate, edges[i], along / length2);
                    vu0_addVectors(candidate, candidate, vertices[indices[i]]);
                    kind = 0x10;
                }
            }
            d2 = i3d_distanceSqPointPoint(sphere, candidate);
            if (d2 <= best) {
                best = d2;
                feature = kind + i;
                copy(point, candidate);
            }
        }

        if (feature >= 0) {
            point[3] = best / radius2;
            id = (id << 16) + feature;
            goto hit;
        }
        return 0;
    }

hit:
    if (contact->report) {
        normal[3] = depth;
        if (!contact->report(contact, id, indices, vertices, normal, point))
            return -1;
    }
    result = 1;
done:
    return result;
}
