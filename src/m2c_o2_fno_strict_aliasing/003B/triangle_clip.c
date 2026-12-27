/* matching device: -O2 schedules both loops as in the rest of the query library.
 * -fno-strict-aliasing is shared with the other sweeps of the library. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));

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

extern f32 D_0069A4B0;
f32 i3d_distanceSqLineSegment(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);
f32 i3d_distanceSqRaySegment(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);

/* matching device: the query keeps its vectors in fixed VU0 registers between
 * the helpers below, as the library does.
 *   vf1-vf3 vertices   vf4-vf6 edges        vf7 origin   vf8 delta
 *   vf9 point          vf10 normal          vf11 plane, start and end distances
 */

/* Loads the vertices and two edges, and forms the normal and plane distance. */
static inline void loadTriangle(Vector normal, Vector *edges, const Vector a, const Vector b, const Vector c)
{
    __asm__ volatile(
        "lqc2 $vf1, 0(%2)\n\t"
        "lqc2 $vf2, 0(%3)\n\t"
        "lqc2 $vf3, 0(%4)\n\t"
        "vsub.xyzw $vf4, $vf2, $vf1\n\t"
        "vsub.xyzw $vf5, $vf3, $vf2\n\t"
        "sqc2 $vf4, 0(%1)\n\t"
        "sqc2 $vf5, 0x10(%1)\n\t"
        "vopmula.xyz ACC, $vf4, $vf5\n\t"
        "vopmsub.xyz $vf10, $vf5, $vf4\n\t"
        "sqc2 $vf10, 0(%0)\n\t"
        "vmul.xyz $vf12, $vf10, $vf1\n\t"
        "vaddy.x $vf12, $vf12, $vf12y\n\t"
        "vaddz.x $vf11, $vf12, $vf12z"
        : : "r"(normal), "r"(edges), "r"(a), "r"(b), "r"(c) : "memory");
}

/* Loads the delta and returns its component along the normal. */
static inline void alongNormal(f32 *result, const Vector delta)
{
    __asm__ volatile(
        "lqc2 $vf8, 0(%1)\n\t"
        "vmul.xyz $vf12, $vf10, $vf8\n\t"
        "vaddy.x $vf12, $vf12, $vf12y\n\t"
        "vaddz.x $vf12, $vf12, $vf12z\n\t"
        "qmfc2 $6, $vf12\n\t"
        "mtc1 $6, %0"
        : "=f"(*result) : "r"(delta) : "$6", "memory");
}

/* Loads the origin and returns its distance from the plane. */
static inline void startDistance(f32 *result, const Vector origin)
{
    __asm__ volatile(
        "lqc2 $vf7, 0(%1)\n\t"
        "vmul.xyz $vf12, $vf10, $vf7\n\t"
        "vaddy.x $vf12, $vf12, $vf12y\n\t"
        "vaddz.x $vf12, $vf12, $vf12z\n\t"
        "vsub.x $vf12, $vf12, $vf11\n\t"
        "vaddx.y $vf11, $vf0, $vf12x\n\t"
        "qmfc2 $6, $vf12\n\t"
        "mtc1 $6, %0"
        : "=f"(*result) : "r"(origin) : "$6", "memory");
}

/* Stores the last edge and returns the plane distance of the end point. */
static inline void endDistance(f32 *result, Vector *edges, const Vector delta)
{
    __asm__ volatile(
        "vsub.xyzw $vf6, $vf1, $vf3\n\t"
        "sqc2 $vf6, 0x20(%1)\n\t"
        "lqc2 $vf8, 0(%2)\n\t"
        "vadd.xyzw $vf12, $vf7, $vf8\n\t"
        "vmul.xyz $vf12, $vf10, $vf12\n\t"
        "vaddy.x $vf12, $vf12, $vf12y\n\t"
        "vaddz.x $vf12, $vf12, $vf12z\n\t"
        "vsubx.x $vf12, $vf12, $vf11x\n\t"
        "vaddx.z $vf11, $vf0, $vf12x\n\t"
        "qmfc2 $6, $vf12\n\t"
        "mtc1 $6, %0"
        : "=f"(*result) : "r"(edges), "r"(delta) : "$6", "memory");
}

/* Stores the last edge and returns the plane distances of both end points. */
static inline void planeDistances(Vector *edges, const Vector origin, f32 *start, f32 *end)
{
    __asm__ volatile(
        "vsub.xyzw $vf6, $vf1, $vf3\n\t"
        "sqc2 $vf6, 0x20(%2)\n\t"
        "lqc2 $vf7, 0(%3)\n\t"
        "vadd.xyzw $vf12, $vf7, $vf8\n\t"
        "vmul.xyz $vf13, $vf10, $vf7\n\t"
        "vaddy.x $vf13, $vf13, $vf13y\n\t"
        "vaddz.x $vf13, $vf13, $vf13z\n\t"
        "vsubx.x $vf13, $vf13, $vf11x\n\t"
        "vaddx.y $vf11, $vf0, $vf13x\n\t"
        "qmfc2 $6, $vf13\n\t"
        "mtc1 $6, %0\n\t"
        "vmul.xyz $vf12, $vf10, $vf12\n\t"
        "vaddy.x $vf12, $vf12, $vf12y\n\t"
        "vaddz.x $vf12, $vf12, $vf12z\n\t"
        "vsubx.x $vf12, $vf12, $vf11x\n\t"
        "vaddx.z $vf11, $vf0, $vf12x\n\t"
        "qmfc2 $6, $vf12\n\t"
        "mtc1 $6, %1"
        : "=&f"(*start), "=f"(*end) : "r"(edges), "r"(origin) : "$6", "memory");
}

/* One half-space test: leaves with the edge number unless the point is inside. */
#define EDGE_TEST(number, edge, vertex)      \
    "vopmula.xyz ACC, " edge ", $vf10\n\t"   \
    "vopmsub.xyz $vf12, $vf10, " edge "\n\t" \
    "vsub.xyzw $vf13, $vf9, " vertex "\n\t"  \
    "vmul.xyz $vf14, $vf12, $vf13\n\t"       \
    "vaddy.x $vf14, $vf14, $vf14y\n\t"       \
    "vaddz.x $vf14, $vf14, $vf14z\n\t"       \
    "mtc1 $0, $f0\n\t"                       \
    "qmfc2 $6, $vf14\n\t"                    \
    "mtc1 $6, $f1\n\t"                       \
    "c.lt.s $f1, $f0\n\t"                    \
    "bc1f 1f\n\t"                            \
    "li %0, " number "\n\t"

/* Returns the first edge the point lies outside of, or 3 inside the face. Inside,
 * it also stores the unit normal and the point projected onto the plane. */
static inline s32 insideFace(Vector normal, Vector point, f32 time)
{
    s32 side;
    __asm__ volatile(
        ".set noreorder\n\t"
        "qmtc2 %3, $vf13\n\t"
        "vmulx.xyzw $vf9, $vf8, $vf13x\n\t"
        "vadd.xyzw $vf9, $vf9, $vf7\n\t"
        EDGE_TEST("0", "$vf4", "$vf1")
        EDGE_TEST("1", "$vf5", "$vf2")
        EDGE_TEST("2", "$vf6", "$vf3")
        "li %0, 3\n\t"
        "vsub.xyzw $vf12, $vf9, $vf1\n\t"
        "vmul.xyz $vf13, $vf10, $vf10\n\t"
        "vaddy.x $vf13, $vf13, $vf13y\n\t"
        "vaddz.x $vf13, $vf13, $vf13z\n\t"
        "vrsqrt Q, $vf0w, $vf13x\n\t"
        "vsub.w $vf13, $vf13, $vf13\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf10, $vf10, Q\n\t"
        "sqc2 $vf10, 0(%1)\n\t"
        "vmul.xyz $vf13, $vf10, $vf12\n\t"
        "vaddy.x $vf13, $vf13, $vf13y\n\t"
        "vaddz.x $vf13, $vf13, $vf13z\n\t"
        "vmulx.xyzw $vf13, $vf10, $vf13x\n\t"
        "vsub.xyzw $vf12, $vf9, $vf13\n\t"
        "sqc2 $vf12, 0(%2)\n"
        "1:\n\t"
        ".set reorder"
        : "=&r"(side) : "r"(normal), "r"(point), "r"(time) : "$6", "$f0", "$f1", "memory");
    return side;
}

/* Squared length of the cross product of an edge and the delta. */
static inline void crossLength(f32 *result, const Vector edge)
{
    __asm__ volatile(
        "lqc2 $vf12, 0(%1)\n\t"
        "vopmula.xyz ACC, $vf12, $vf8\n\t"
        "vopmsub.xyz $vf12, $vf8, $vf12\n\t"
        "vmul.xyz $vf13, $vf12, $vf12\n\t"
        "vaddy.x $vf13, $vf13, $vf13y\n\t"
        "vaddz.x $vf13, $vf13, $vf13z\n\t"
        "qmfc2 $6, $vf13\n\t"
        "mtc1 $6, %0"
        : "=f"(*result) : "r"(edge) : "$6", "memory");
}

static inline void pointOnEdge(Vector out, const Vector edge, const Vector vertex, f32 along)
{
    __asm__ volatile(
        "qmtc2 %3, $vf14\n\t"
        "lqc2 $vf12, 0(%1)\n\t"
        "lqc2 $vf13, 0(%2)\n\t"
        "vmulx.xyzw $vf15, $vf12, $vf14x\n\t"
        "vadd.xyzw $vf15, $vf15, $vf13\n\t"
        "sqc2 $vf15, 0(%0)"
        : : "r"(out), "r"(edge), "r"(vertex), "r"(along) : "memory");
}

/* matching device: specialize both queries before optimization, as in the other
 * triangle sweeps. */
#define QUERY i3d_queryTriangleSphereAlongLine
#define SEGMENT 1
#define EDGE_DISTANCE i3d_distanceSqLineSegment
#include "triangle_clip.h"
#undef QUERY
#undef SEGMENT
#undef EDGE_DISTANCE

#define QUERY i3d_queryTriangleSphereAlongRay
#define SEGMENT 0
#define EDGE_DISTANCE i3d_distanceSqRaySegment
#include "triangle_clip.h"
#undef QUERY
#undef SEGMENT
#undef EDGE_DISTANCE
