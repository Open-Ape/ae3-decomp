#include "common.h"

typedef struct { f32 x, y, z, w; } Vec __attribute__((aligned(16)));
typedef struct { Vec origin, direction; } Ray;
extern u32 D_0069A4B0;

/* matching device: the VU keeps the vertices, normal and reciprocal across the scalar tests */
#define CROSS(dst, a, b) \
    "vopmula.xyz ACC," a "," b "\n\t" \
    "vopmsub.xyz " dst "," b "," a "\n\t"
#define SUM_XYZ(dst, src) \
    "vmulax.w ACC,$vf0," src "x\n\t" \
    "vmadday.w ACC,$vf0," src "y\n\t" \
    "vmaddz.w " dst ",$vf0," src "z\n\t"

/* Intersects a line with a triangle; returns the normal and the hit point with its parameter. Mode bit 0 forbids hits
 * before the start, bit 1 hits behind the end. */
s32 i3d_intersectTriangle(const Ray *ray, const u16 *tri, const Vec *vertices,
                  Vec *normal, Vec *point, u8 twoSided, u32 mode)
{
    s32 result;
    /* matching device: indexed triangle fetch, cross product and ray projection */
    __asm__ volatile(
        "lhu $8,0(%1)\n\tlhu $9,2(%1)\n\tlhu $10,4(%1)\n\t"
        "sll $8,$8,4\n\tsll $9,$9,4\n\tsll $10,$10,4\n\t"
        "add $8,$8,%2\n\tadd $9,$9,%2\n\tadd $10,$10,%2\n\t"
        "lqc2 $vf11,0($8)\n\tlqc2 $vf12,0($9)\n\tlqc2 $vf13,0($10)\n\t"
        "lqc2 $vf14,0(%0)\n\tlqc2 $vf15,16(%0)\n\t"
        "vsub.xyz $vf6,$vf12,$vf11\n\t"
        "vsub.xyz $vf7,$vf13,$vf12\n\t"
        CROSS("$vf9","$vf6","$vf7")
        "vmul.xyz $vf10,$vf9,$vf15\n\t"
        SUM_XYZ("$vf9","$vf10")
        "vdiv Q,$vf0w,$vf9w\n\t"
        "sqc2 $vf9,0(%3)"
        : : "r"(ray), "r"(tri), "r"(vertices), "r"(normal)
        : "$8", "$9", "$10", "memory");
    f32 dot = normal->w;
    if (!twoSided && dot < 0.0f)
        return 0;
    if (dot == 0.0f)
        return 0;
    /* matching device: compute the parameter where the ray meets the plane */
    __asm__ volatile(
        "vsub.xyzw $vf4,$vf11,$vf14\n\t"
        "vmul.xyzw $vf4,$vf9,$vf4\n\t"
        SUM_XYZ("$vf4","$vf4")
        "vmulq.w $vf10,$vf4,Q\n\t"
        "sqc2 $vf10,0(%0)" : : "r"(point) : "memory");
    if ((mode & 1) && point->w < 0.0f)
        return 0;
    if ((mode & 2) && point->w > 1.0f)
        return 0;

    /* matching device: compare the three edge normals at once, allowing epsilon; the VU flag test, its
       branch and the store of the hit point are one sequence */
    __asm__ volatile(
        "addi %0,$0,1\n\t"
        "qmtc2 %1,$vf8\n\t"
        "vmulaw.xyzw ACC,$vf15,$vf10w\n\t"
        "vmaddw.xyz $vf10,$vf14,$vf0w\n\t"
        "vsub.xyzw $vf1,$vf11,$vf10\n\t"
        "vsub.xyzw $vf2,$vf12,$vf10\n\t"
        "vsub.xyzw $vf3,$vf13,$vf10\n\t"
        CROSS("$vf4","$vf1","$vf2")
        CROSS("$vf5","$vf2","$vf3")
        CROSS("$vf6","$vf3","$vf1")
        "vmul.xyzw $vf1,$vf4,$vf5\n\t"
        "vmul.xyzw $vf2,$vf5,$vf6\n\t"
        "vmul.xyzw $vf3,$vf6,$vf4\n\t"
        "vaddy.x $vf1,$vf1,$vf1y\n\t"
        "vaddx.y $vf2,$vf2,$vf2x\n\t"
        "vaddx.z $vf3,$vf3,$vf3x\n\t"
        "vaddx.xyz $vf8,$vf0,$vf8x\n\t"
        "vaddaz.x ACC,$vf1,$vf1z\n\t"
        "vaddaz.y ACC,$vf2,$vf2z\n\t"
        "vadday.z ACC,$vf3,$vf3y\n\t"
        "vmaddw.xyz $vf0,$vf8,$vf0w\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
        "cfc2 $8,$vi16\n\t"
        "andi $8,$8,2\n\t"
        ".set noreorder\n\t"
        "bnezl $8,1f\n\t"
        "addi %0,$0,0\n"
        "1:\n\t"
        ".set reorder\n\t"
        "sqc2 $vf10,0(%2)"
        : "=&r"(result) : "r"(D_0069A4B0), "r"(point) : "$8", "memory");
    return result;
}
