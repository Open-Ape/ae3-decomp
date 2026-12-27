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
f32 i3d_distanceSqSegmentSegment(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);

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

/* matching device: these two are macros so that the distance is written straight into the caller's
 * variable. The query later takes its absolute value in the same register. */

/* Loads the origin and yields its distance from the plane. */
#define START_DISTANCE(result, origin)       \
    __asm__ volatile(                        \
        "lqc2 $vf7, 0(%1)\n\t"               \
        "vmul.xyz $vf12, $vf10, $vf7\n\t"    \
        "vaddy.x $vf12, $vf12, $vf12y\n\t"   \
        "vaddz.x $vf12, $vf12, $vf12z\n\t"   \
        "vsubx.x $vf12, $vf12, $vf11x\n\t"   \
        "vaddx.y $vf11, $vf0, $vf12x\n\t"    \
        "qmfc2 $6, $vf12\n\t"                \
        "mtc1 $6, %0"                        \
        : "=f"(result) : "r"(origin) : "$6", "memory")

/* Stores the last edge and yields the plane distance of the end point. */
#define END_DISTANCE(result, edges, delta)   \
    __asm__ volatile(                        \
        "vsub.xyzw $vf6, $vf1, $vf3\n\t"     \
        "sqc2 $vf6, 0x20(%1)\n\t"            \
        "lqc2 $vf8, 0(%2)\n\t"               \
        "vadd.xyzw $vf12, $vf7, $vf8\n\t"    \
        "vmul.xyz $vf12, $vf10, $vf12\n\t"   \
        "vaddy.x $vf12, $vf12, $vf12y\n\t"   \
        "vaddz.x $vf12, $vf12, $vf12z\n\t"   \
        "vsubx.x $vf12, $vf12, $vf11x\n\t"   \
        "vaddx.z $vf11, $vf0, $vf12x\n\t"    \
        "qmfc2 $6, $vf12\n\t"                \
        "mtc1 $6, %0"                        \
        : "=f"(result) : "r"(edges), "r"(delta) : "$6", "memory")

/* Returns the radius scaled by the length of the normal, to compare with the unscaled distances. */
static inline f32 scaledRadius(void)
{
    f32 result;
    __asm__ volatile(
        "vmul.xyz $vf12, $vf10, $vf10\n\t"
        "vaddy.x $vf12, $vf12, $vf12y\n\t"
        "vaddz.x $vf12, $vf12, $vf12z\n\t"
        "vsqrt Q, $vf12x\n\t"
        "vwaitq\n\t"
        "vmulq.w $vf12, $vf7, Q\n\t"
        "vaddw.x $vf12, $vf0, $vf12w\n\t"
        "qmfc2 $6, $vf12\n\t"
        "mtc1 $6, %0"
        : "=f"(result) : : "$6");
    return result;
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

/* Tests a moving sphere against a triangle: first the face, then its three edges. The low bits
 * of the reported ID distinguish the face, a vertex and the interior of an edge. */
s32 i3d_queryTriangleSphereAlongSegment(const Sweep *sweep, const u16 *indices, const Vector *vertices, Contact *contact, u32 id, u8 twoSided)
{
    Vector normal, edges[3], point;
    f32 along, near;
    f32 start, end, time, facing, length;
    s32 i;

    loadTriangle(normal, edges, vertices[indices[0]], vertices[indices[1]], vertices[indices[2]]);
    START_DISTANCE(start, sweep->origin);
    if (!twoSided && start > 0.0f)
        return 0;
    END_DISTANCE(end, edges, sweep->delta);
    facing = -start;
    if (start * end >= 0.0f) {
        /* Both ends lie on one side: miss if both are out of reach. */
        f32 reach = scaledRadius();
        start = __builtin_fabsf(start);
        end = __builtin_fabsf(end);
        if (reach < start && reach < end)
            return 0;
        time = start < end ? 0.0f : 1.0f;
    } else {
        start = __builtin_fabsf(start);
        end = __builtin_fabsf(end);
        time = 0.0f;
        if (start + end != 0.0f)
            time = start / (start + end);
    }
    i = insideFace(normal, point, time);
    if (i == 3) {
        id = (id << 16) + 3;
    } else {
        f32 radius2 = sweep->origin[3] * sweep->origin[3];
        for (i = 0; i < 3; i++) {
            crossLength(&length, edges[i]);
            if (length < D_0069A4B0)
                continue;
            if (i3d_distanceSqSegmentSegment(vertices[indices[i]], edges[i], sweep->origin, sweep->delta, &along, &near) <= radius2) {
                s32 feature = i;
                if (along != 0.0f && along != 1.0f)
                    feature = i | 0x10;
                pointOnEdge(point, edges[i], vertices[indices[i]], along);
                id = (id << 16) + feature;
                goto report;
            }
        }
        return 0;
    }
report:
    if (contact->report) {
        point[3] = time;
        normal[3] = facing;
        if (!contact->report(contact, id, indices, vertices, normal, point))
            return -1;
    }
    return 1;
}
