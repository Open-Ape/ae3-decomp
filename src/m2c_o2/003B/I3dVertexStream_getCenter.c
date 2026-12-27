#include "common.h"

typedef struct { u128 *points; u32 pad, count; } Set;

/* Calculates the middle point of all vertices of a stream, from which the drawing functions probably get the depth for
 * sorting. */
void I3dVertexStream_getCenter(Set *s, u128 *out)
{
    u32 count = s->count;
    /* matching device: accumulate only the xyz components in vf4 */
    __asm__ volatile("vmove.xyzw $vf4,$vf0");
    u128 *p = s->points;
    u128 *end = p + count;
    do {
        /* matching device: load and add each point as one VU operation */
        __asm__ volatile("lqc2 $vf5,0(%0)\n\tvadd.xyz $vf4,$vf4,$vf5" : : "r"(p) : "memory");
        ++p;
    } while (p != end);
    f32 scale = 1.0f / count;
    /* matching device: broadcast the reciprocal to xyz */
    __asm__ volatile("qmtc2 %0,$vf5\n\tvmulx.xyz $vf4,$vf4,$vf5x" : : "r"(scale));
    /* matching device: store the VU result in the return delay slot */
    __asm__ volatile("sqc2 $vf4,0(%0)" : : "r"(out) : "memory");
}
