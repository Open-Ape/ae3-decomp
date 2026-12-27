/* Oriented box intersection. The VU compares three separating axes
 * together, with the sign flag reporting a gap in any active lane.
 * Test the six face normals first, then the nine edge cross products.
 */
typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Frame[4];

#define MUL3(v,a,b,c) \
    "vmul.xyzw $vf10, " v ", " a "\n\t" \
    "vmul.xyzw $vf11, " v ", " b "\n\t" \
    "vmul.xyzw $vf12, " v ", " c "\n\t"

#define DOT_TAIL \
    "vaddx.y $vf11, $vf11, $vf11x\n\t" \
    "vaddx.z $vf12, $vf12, $vf12x\n\t" \
    "vaddaz.x ACC, $vf10, $vf10z\n\t" \
    "vaddaz.y ACC, $vf11, $vf11z\n\t" \
    "vadday.z ACC, $vf12, $vf12y\n\t"

#define PROJECT(v,a,b,c,out) \
    MUL3(v,a,b,c) \
    "vaddy.x $vf10, $vf10, $vf10y\n\t" DOT_TAIL \
    "vmaddx.xyz " out ", $vf0, $vf0x\n\t"

#define READ_GAP(reg) \
    "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t" \
    "cfc2 " reg ", $vi16\n\t" \
    "andi " reg ", " reg ", 2\n\t"

/* One axis of A crossed with all three axes of B. u and v are the
 * remaining two components in cyclic order. */
#define EDGE_TEST(axis,b,c,ab,ac,u,v) \
    "vmula" v ".xyzw ACC, " b ", $vf1" v "\n\t" \
    "vmsub" u ".xyzw $vf10, " c ", $vf1" u "\n\t" \
    "vmula" v ".xyzw ACC, " ab ", $vf2" v "\n\t" \
    "vmadd" u ".xyzw $vf11, " ac ", $vf2" u "\n\t" \
    "vopmula.xyz ACC, " axis ", $vf3\n\t" \
    "vopmsub.xyz $vf12, $vf13, " axis "\n\t" \
    "vabs.xyzw $vf10, $vf10\n\t" \
    "vadda.xyzw ACC, $vf11, $vf12\n\t" \
    "vmsubw.xyz $vf0, $vf10, $vf0w\n\t" \
    READ_GAP("$8") \
    "bnez $8, 1f\n\tnop\n\t"

/* Tells whether two turned boxes touch, each given by half sizes and matrix. */
int i3d_testOrientedBoxes(const Vector extentA, const Frame a, const Vector extentB, const Frame b)
{
    Frame rotation;
    int separated, intersects;

    /* R[i,j] = dot(A[i], B[j]). Keep |R| in vf13..15. */
    __asm__ volatile(
        "lqc2 $vf4, 0(%2)\n\t"
        "lqc2 $vf7, 0(%4)\n\t"
        "lqc2 $vf8, 16(%4)\n\t"
        "lqc2 $vf9, 32(%4)\n\t"
        PROJECT("$vf4","$vf7","$vf8","$vf9","$vf1")
        "lqc2 $vf5, 16(%2)\n\t"
        "vabs.xyz $vf13, $vf1\n\t"
        "vmul.xyzw $vf10, $vf5, $vf7\n\t"
        "sqc2 $vf1, 0(%5)\n\t"
        "vmul.xyzw $vf11, $vf5, $vf8\n\t"
        "vmul.xyzw $vf12, $vf5, $vf9\n\t"
        "vaddy.x $vf10, $vf10, $vf10y\n\t"
        "lqc2 $vf2, 48(%2)\n\t"
        DOT_TAIL
        "vmaddx.xyz $vf1, $vf0, $vf0x\n\t"
        "lqc2 $vf6, 32(%2)\n\t"
        "vabs.xyz $vf14, $vf1\n\t"
        "vmul.xyzw $vf10, $vf6, $vf7\n\t"
        "sqc2 $vf1, 16(%5)\n\t"
        "vmul.xyzw $vf11, $vf6, $vf8\n\t"
        "vmul.xyzw $vf12, $vf6, $vf9\n\t"
        "vaddy.x $vf10, $vf10, $vf10y\n\t"
        "lqc2 $vf3, 48(%4)\n\t"
        DOT_TAIL
        "vmaddx.xyz $vf1, $vf0, $vf0x\n\t"
        "vabs.xyz $vf15, $vf1\n\t"
        "sqc2 $vf1, 32(%5)\n\t"
        /* A face test: |A^T (a-b)| <= extentA + |R| extentB. */
        "vsub.xyzw $vf1, $vf2, $vf3\n\t"
        "lqc2 $vf3, 0(%3)\n\t"
        PROJECT("$vf1","$vf4","$vf5","$vf6","$vf4")
        MUL3("$vf3","$vf13","$vf14","$vf15")
        "vabs.xyz $vf5, $vf4\n\t"
        "vaddy.x $vf10, $vf10, $vf10y\n\t"
        "vaddx.y $vf11, $vf11, $vf11x\n\t"
        "vaddx.z $vf12, $vf12, $vf12x\n\t"
        "lqc2 $vf2, 0(%1)\n\t"
        "vaddaz.x ACC, $vf10, $vf10z\n\t"
        "vaddaz.y ACC, $vf11, $vf11z\n\t"
        "vadday.z ACC, $vf12, $vf12y\n\t"
        "vmaddaw.xyz ACC, $vf2, $vf0w\n\t"
        "vmsubw.xyz $vf0, $vf5, $vf0w\n\t"
        READ_GAP("%0")
        : "=r"(separated) : "r"(extentA), "r"(a), "r"(extentB), "r"(b), "r"(rotation) : "memory");
    if (separated)
        return 0;

    /* B face test uses the transposed absolute rotation. */
    __asm__ volatile(
        PROJECT("$vf1","$vf7","$vf8","$vf9","$vf7")
        "vmulax.xyzw ACC, $vf13, $vf2x\n\t"
        "vmadday.xyzw ACC, $vf14, $vf2y\n\t"
        "vmaddaz.xyzw ACC, $vf15, $vf2z\n\t"
        "vabs.xyz $vf8, $vf7\n\t"
        "vmaddaw.xyz ACC, $vf3, $vf0w\n\t"
        "vmsubw.xyz $vf0, $vf8, $vf0w\n\t"
        READ_GAP("%0")
        : "=r"(separated));
    if (separated)
        return 0;

    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t"
        "vmove.xyzw $vf1, $vf4\n\t"
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 16(%1)\n\t"
        "lqc2 $vf6, 32(%1)\n\t"
        "vmove.xyzw $vf7, $vf13\n\t"
        "vmove.xyzw $vf8, $vf14\n\t"
        "vmove.xyzw $vf9, $vf15\n\t"
        "vsub.xyzw $vf13, $vf0, $vf3\n\t"
        "addi %0, $0, 0\n\t"
        EDGE_TEST("$vf7","$vf5","$vf6","$vf8","$vf9","y","z")
        EDGE_TEST("$vf8","$vf6","$vf4","$vf9","$vf7","z","x")
        EDGE_TEST("$vf9","$vf4","$vf5","$vf7","$vf8","x","y")
        "addi %0, $0, 1\n\t"
        "1:\n\t.set pop"
        : "=r"(intersects) : "r"(rotation) : "$8", "memory");
    return intersects;
}

/* Project a world direction into the three local axes of a box. */
void i3d_rotateIntoFrame(Vector out, const Frame basis, const Vector direction)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "lqc2 $vf6, 16(%1)\n\t"
        "lqc2 $vf7, 32(%1)\n\t"
        PROJECT("$vf4","$vf5","$vf6","$vf7","$vf2")
        : : "r"(direction), "r"(basis) : "memory");
    __asm__ volatile("sqc2 $vf2, 0(%0)" : : "r"(out) : "memory");
}

/* Compare the projected moment against the box support on each cross axis. */
int i3d_testBoxCrossAxes(const Vector moment, const Vector direction, const Vector extent, const Frame basis)
{
    register int separated asm("$2");
    __asm__ volatile(
        "lqc2 $vf2, 0(%1)\n\t"
        "lqc2 $vf3, 0(%2)\n\t"
        "lqc2 $vf4, 0(%3)\n\t"
        "lqc2 $vf5, 0(%4)\n\t"
        "lqc2 $vf6, 16(%4)\n\t"
        "lqc2 $vf7, 32(%4)\n\t"
        "vabs.xyzw $vf3, $vf3\n\t"
        MUL3("$vf2","$vf5","$vf6","$vf7")
        "vsub.xyz $vf14, $vf0, $vf4\n\t"
        "vaddy.x $vf10, $vf10, $vf10y\n\t"
        DOT_TAIL
        "vmaddx.xyz $vf2, $vf0, $vf0x\n\t"
        "vabs.xyzw $vf2, $vf2\n\t"
        "vopmula.xyz ACC, $vf3, $vf4\n\t"
        "vopmsub.xyz $vf1, $vf14, $vf3\n\t"
        "vsub.xyz $vf0, $vf1, $vf2\n\t"
        READ_GAP("%0")
        : "=r"(separated) : "r"(moment), "r"(direction), "r"(extent), "r"(basis) : "memory");
    return !separated;
}

/* Compare |direction x origin| with the three sums of projected radii.
 * The library returns -2 for intersection and zero for separation. */
#define LINE_AXES \
    "vopmula.xyz ACC, $vf7, $vf8\n\t" \
    "vopmsub.xyz $vf11, $vf8, $vf7\n\t" \
    "vsub.xyz $vf12, $vf0, $vf6\n\t" \
    "vabs.xyz $vf11, $vf11\n\t" \
    "vopmula.xyz ACC, $vf6, $vf9\n\t" \
    "vopmsub.xyz $vf5, $vf9, $vf12\n\t" \
    "vsub.xyz $vf0, $vf5, $vf11\n\t" \
    READ_GAP("$8")

/* Tells whether an endless line goes through a box that lies along the axes around the origin. */
int i3d_testBoxLine(const Vector origin, const Vector direction, const Vector extent)
{
    int result;
    __asm__ volatile(
        "lqc2 $vf7, 0(%1)\n\t"
        "lqc2 $vf8, 0(%0)\n\t"
        "lqc2 $vf6, 0(%2)\n\t"
        "vabs.xyz $vf9, $vf7\n\t"
        LINE_AXES
        : : "r"(origin), "r"(direction), "r"(extent) : "$8", "memory");
    __asm__ volatile("addi %0, $8, -2" : "=r"(result));
    return result;
}

/* For a segment, test its midpoint and half-length against the faces first. */
int i3d_testBoxSegment(const Vector start, const Vector delta, const Vector extent)
{
    int result;
    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t"
        "lui %0, 0x3f00\n\t"
        "ctc2 %0, $vi21\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf6, 0(%3)\n\t"
        "addi %0, $0, 0\n\t"
        "vmuli.xyz $vf7, $vf5, I\n\t"
        "vadd.xyz $vf8, $vf4, $vf7\n\t"
        "vabs.xyz $vf9, $vf7\n\t"
        "vabs.xyz $vf10, $vf8\n\t"
        "vadda.xyz ACC, $vf6, $vf9\n\t"
        "vmsubw.xyz $vf0, $vf10, $vf0w\n\t"
        READ_GAP("$8")
        "bnez $8, 1f\n\tnop\n\t"
        LINE_AXES
        "addi %0, $8, -2\n\t"
        "1:\n\t.set pop"
        : "=&r"(result) : "r"(start), "r"(delta), "r"(extent) : "$8", "memory");
    return result;
}
