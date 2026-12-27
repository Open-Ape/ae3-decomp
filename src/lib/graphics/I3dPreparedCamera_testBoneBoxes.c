#include "common.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Matrix[4];

/* An oriented box: three half axes and a centre, one per bone. */
typedef struct Shape {
    u32 tag;
    Matrix *boxes;
    u8 pad[6];
    u16 count;
} Shape;

s32 I3dPreparedCamera_testBox(void *, Matrix);

/* matching device: the box corners stay in fixed VU0 registers between the steps below. */
#define VU0_LOAD(r0, r1, r2, r3, m) \
    __asm__ __volatile__("lqc2 $" #r0 ",0x0(%0)\n\tlqc2 $" #r1 ",0x10(%0)\n\t" \
                         "lqc2 $" #r2 ",0x20(%0)\n\tlqc2 $" #r3 ",0x30(%0)" : : "r"(m))

/* Transforms one row of the box in place with the bone matrix in vf4 to vf7. */
#define VU0_TRANSFORM(r) \
    __asm__ __volatile__("vmulax.xyzw ACC,$vf4,$" #r "x\n\tvmadday.xyzw ACC,$vf5,$" #r "y\n\t" \
                         "vmaddaz.xyzw ACC,$vf6,$" #r "z\n\tvmaddw.xyzw $" #r ",$vf7,$" #r "w")

/* Two corners on the same edge: centre +- z +- y, then plus and minus the first axis. */
#define VU0_CORNERS(plus, minus, opz, opy) \
    __asm__ __volatile__("vmulaw.xyzw ACC,$vf11,$vf0w\n\t" opz ".xyzw ACC,$vf10,$vf0w\n\t" \
                         opy ".xyzw ACC,$vf9,$vf0w\n\tvmaddw.xyzw $" #plus ",$vf8,$vf0w\n\t" \
                         "vmsubw.xyzw $" #minus ",$vf8,$vf0w")

/* Widens the two running ranges, one per side of the first axis. */
#define VU0_WIDEN(plus, minus) \
    __asm__ __volatile__("vmini.xyz $vf12,$vf12,$" #plus "\n\tvmax.xyz $vf13,$vf13,$" #plus "\n\t" \
                         "vmini.xyz $vf14,$vf14,$" #minus "\n\tvmax.xyz $vf15,$vf15,$" #minus)

/* Fits one box around the boxes of all bones and tests it against the view. */
s32 I3dPreparedCamera_testBoneBoxes(void *view, u16 **indices, Shape *shape, Matrix transform, Matrix *bones)
{
    Matrix box;
    u16 *index = *indices;
    Matrix *boxes = shape->boxes;
    u32 count = shape->count;
    u32 i;

    for (i = 0; i < count; i++, index++) {
        VU0_LOAD(vf4, vf5, vf6, vf7, bones[*index]);
        VU0_LOAD(vf8, vf9, vf10, vf11, boxes[i]);
        VU0_TRANSFORM(vf8);
        VU0_TRANSFORM(vf9);
        VU0_TRANSFORM(vf10);
        VU0_TRANSFORM(vf11);
        if (i == 0) {
            __asm__ __volatile__("vmove.xyzw $vf12,$vf11\n\tvmove.xyzw $vf13,$vf11\n\t"
                                 "vmove.xyzw $vf14,$vf11\n\tvmove.xyzw $vf15,$vf11");
        }
        VU0_CORNERS(vf4, vf5, "vmsubaw", "vmsubaw");
        VU0_CORNERS(vf6, vf7, "vmsubaw", "vmaddaw");
        VU0_WIDEN(vf4, vf5);
        VU0_WIDEN(vf6, vf7);
        VU0_CORNERS(vf4, vf5, "vmaddaw", "vmsubaw");
        VU0_CORNERS(vf6, vf7, "vmaddaw", "vmaddaw");
        VU0_WIDEN(vf4, vf5);
        VU0_WIDEN(vf6, vf7);
    }
    /* Half extent in vf4 and centre in vf5. */
    __asm__ __volatile__("vmini.xyz $vf12,$vf12,$vf14\n\tvmax.xyz $vf13,$vf13,$vf15\n\t"
                         "ctc2 %0,$vi21\n\tvsub.xyz $vf4,$vf13,$vf12\n\tvadd.xyz $vf5,$vf13,$vf12\n\t"
                         "vmuli.xyz $vf4,$vf4,I\n\tvmuli.xyz $vf5,$vf5,I" : : "r"(0.5f));
    VU0_LOAD(vf12, vf13, vf14, vf15, transform);
    __asm__ __volatile__("vmulx.xyzw $vf8,$vf12,$vf4x\n\tvmuly.xyzw $vf9,$vf13,$vf4y\n\t"
                         "vmulz.xyzw $vf10,$vf14,$vf4z\n\tvmulax.xyzw ACC,$vf12,$vf5x\n\t"
                         "vmadday.xyzw ACC,$vf13,$vf5y\n\tvmaddaz.xyzw ACC,$vf14,$vf5z\n\t"
                         "vmaddw.xyzw $vf11,$vf15,$vf0w");
    __asm__ __volatile__("sqc2 $vf8,%0\n\tsqc2 $vf9,%1\n\tsqc2 $vf10,%2\n\tsqc2 $vf11,%3"
                         : "=m"(box[0]), "=m"(box[1]), "=m"(box[2]), "=m"(box[3]));
    return I3dPreparedCamera_testBox(view, box);
}
