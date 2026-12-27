#include "common.h"

typedef struct { u128 row[4]; } Matrix;
typedef struct { u8 pad[0x2E0]; Matrix sides, inner, depth; } Planes;

/* matching device: plane tests reuse vf8, vf10 and vf11 between VU batches */
#define LOAD_PLANES(base) \
    "lqc2 $vf4,0(" base ")\n\t" \
    "lqc2 $vf5,16(" base ")\n\t" \
    "lqc2 $vf6,32(" base ")\n\t" \
    "lqc2 $vf7,48(" base ")\n\t"
#define PROJECT \
    "vmulax.xyzw ACC,$vf4,$vf8x\n\t" \
    "vmadday.xyzw ACC,$vf5,$vf8y\n\t" \
    "vmaddaz.xyzw ACC,$vf6,$vf8z\n\t"
#define SUB_RADIUS \
    "vmsubax.xyzw ACC,$vf11,$vf10x\n\t" \
    "vmaddw.xyzw $vf0,$vf7,$vf8w\n\t"
#define WAIT_FLAGS "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"

/* Tests a sphere in world coordinates against the view: 0 outside, 1 completely inside the drawable area, 2 probably
 * needs clipping. Optionally returns its depth. */
s32 I3dPreparedCamera_testSphere(Planes *p, const u128 *center, u32 *distance, f32 radius)
{
    /* matching device: retain the three addresses and MAC status across the plane batches */
    register Matrix *depth asm("t6") = &p->depth;
    register Matrix *sides asm("t7");
    register Matrix *inner asm("a0");
    register u32 flags asm("t5");
    register u32 z asm("t7");
    register u32 nearFlags asm("t7");
    /* matching device: prefetch the next set of planes */
    __asm__ volatile("pref 0,0(%1)" : "+r"(p) : "r"(depth));
    sides = &p->sides;
    /* matching device: reject if outside one of the four side planes */
    __asm__ volatile(
        "lqc2 $vf8,0(%1)\n\t"
        LOAD_PLANES("%2")
        "vmaxw.xyzw $vf11,$vf0,$vf0w\n\t"
        "qmtc2 %3,$vf10\n\t"
        PROJECT
        "vmaddax.xyzw ACC,$vf11,$vf10x\n\t"
        "vmaddw.xyzw $vf0,$vf7,$vf8w\n\t"
        WAIT_FLAGS
        "cfc2 %0,$vi17"
        : "=r"(flags) : "r"(center), "r"(sides), "r"(radius) : "memory");
    flags &= 0xF0;
    /* matching device: preserve the neighboring load and store order. */
    while (0) {}
    /* matching device: compute the inner planes address after the side mask */
    __asm__("" : "+r"(p) : "r"(flags));
    inner = &p->inner;
    if (flags)
        return 0;
    /* matching device: test the two depth planes and preserve projected z */
    __asm__ volatile(
        "pref 0,0(%2)\n\t"
        LOAD_PLANES("%1")
        PROJECT
        "vmaddax.xy ACC,$vf11,$vf10x\n\t"
        "vmaddw.xyz $vf9,$vf7,$vf8w\n\t"
        WAIT_FLAGS
        "cfc2 %0,$vi17"
        : "=r"(flags) : "r"(depth), "r"(inner) : "memory");
    flags &= 0xC0;
    /* matching device: transfer the z component through the low word */
    __asm__ volatile("vaddz.x $vf9,$vf0,$vf9z");
    __asm__ volatile("qmfc2 %0,$vf9" : "=r"(z));
    if (flags)
        return 0;
    if (distance)
        *distance = z;

    flags = 1;
    /* matching device: overlap the next plane loads with the MAC latency */
    __asm__ volatile(
        PROJECT SUB_RADIUS
        LOAD_PLANES("%1")
        "vnop\n\tcfc2 %0,$vi17"
        : "=r"(nearFlags) : "r"(inner), "r"(flags) : "memory");
    if (!(nearFlags & 0xC0)) {
        /* matching device: finish the inner tests in the VU */
        __asm__ volatile(
            PROJECT SUB_RADIUS WAIT_FLAGS
            "cfc2 %0,$vi17" : "=r"(flags));
        flags = flags & 0xF0;
    }
    /* matching device: preserve the MAC result join */
    __asm__("" : "+r"(flags));
    /* matching device: keep the two visibility states in the conditional move */
    register s32 visible asm("v0") = 1;
    register s32 inside asm("t7") = 2;
    __asm__("movn %0,%1,%2" : "+r"(visible) : "r"(inside), "r"(flags));
    return visible;
}
