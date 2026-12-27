/* matching device: -O2 schedules both loops. -fno-strict-aliasing keeps the index
 * loads ordered with the callback spill and permits whole-vector copies. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
typedef struct { Vector lanes; } Block;

/* The fourth origin lane supplies the radius. The callback receives the
 * face normal and the contact point with its time in the fourth lane. */
typedef struct Contact Contact;
struct Contact {
    u8 unknown[16];
    s32 (*report)(Contact *, u32, const u16 *, const Vector *, const Vector, const Vector);
};
typedef struct {
    Vector origin;
    Vector delta;
} Sweep;

void vu0_subtractVectors(Vector, const Vector, const Vector);
void vu0_scaleVector(Vector, const Vector, f32);
f32 vu0_dotProduct(const Vector, const Vector);
f32 i3d_distanceSqRaySegment(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);
s32 i3d_intersectCapsuleRay(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);
f32 i3d_distanceSqSegmentSegment(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);
s32 i3d_intersectCapsuleSegment(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);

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

/* matching device: VU0 addition uses all four lanes. */
static inline void add(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vadd.xyzw $vf6, $vf4, $vf5\n\t"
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

/* matching device: normalize XYZ with the VU0 reciprocal square root. */
static inline void normalize(Vector v)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vmul.xyz $vf5, $vf4, $vf4\n\t"
        "vaddy.x $vf5, $vf5, $vf5y\n\t"
        "vaddz.x $vf5, $vf5, $vf5z\n\t"
        "vrsqrt Q, $vf0w, $vf5x\n\t"
        "vsub.w $vf6, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf6, $vf4, Q\n\t"
        "sqc2 $vf6, 0(%0)"
        : : "r"(v) : "memory");
}

static inline void copy(Vector dst, const Vector src)
{
    *(Block *)dst = *(const Block *)src;
}

/* matching device: specialize both queries before optimization. An inlined
 * dispatcher changes the register assigned to the contact ID. */
#define QUERY i3d_queryTriangleFirstContactAlongSegment
#define SEGMENT 1
#define EDGE_DISTANCE i3d_distanceSqSegmentSegment
#define EDGE_HITS i3d_intersectCapsuleSegment
#include "triangle_sweep.h"
#undef QUERY
#undef SEGMENT
#undef EDGE_DISTANCE
#undef EDGE_HITS

#define QUERY i3d_queryTriangleFirstContactAlongRay
#define SEGMENT 0
#define EDGE_DISTANCE i3d_distanceSqRaySegment
#define EDGE_HITS i3d_intersectCapsuleRay
#include "triangle_sweep.h"
#undef QUERY
#undef SEGMENT
#undef EDGE_DISTANCE
#undef EDGE_HITS
