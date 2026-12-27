/*
 * The size of the octree of the light regions.
 */

#include "game/models/scene_math.h"

/* Sets the box of the tree so that all its regions with a border fit into it. The first one replaces the start value. */
extern "C" void LightTree_fitToRegions(LightTree *self)
{
    /* matching device: the registers of the two corners and of both copies of the start of the list. */
    register Floats high asm("vf2"), low asm("vf3");
    u128 lowZero;
    register LightRegion **regions asm("$9");
    u128 highZero = 0;
    /* matching device: keeps the two zeros apart. */
    asm("" : "+r"(highZero));
    LightRegion **finish = self->regions.finish;
    register LightRegion **start asm("$12") = self->regions.start;
    s32 count = finish - start;
    /* matching device: the second zero is made after the count. */
    asm("" : "+r"(count), "=r"(lowZero));
    lowZero = 0;
    if (count != 0) {
        /* matching device: hides from the compiler that this is zero. */
        asm("" : "+r"(lowZero));
        regions = start;
        high = (Floats)highZero;
        low = (Floats)lowZero;
        s32 found = 0;
        for (u32 i = 0;; i++) {
            if (i >= (u32)(finish - regions)) {
                Floats sum, difference, half;
                sum = __builtin_mips5900_vadd(15, high, low, sum);
                difference = __builtin_mips5900_vsub(15, high, low, difference);
                self->halfSize.quad = (u128)__builtin_mips5900_vmulf(15, difference, 0.5f, half);
                self->center.quad = (u128)__builtin_mips5900_vmulf(15, sum, 0.5f, half);
                break;
            }
            LightRegion *region = regions[i];
            if (region->shape >= 0) {
                high = __builtin_mips5900_vmax(15, high, (Floats)region->high.quad, high);
                low = __builtin_mips5900_vmini(15, low, (Floats)region->low.quad, low);
                if (!found) {
                    high = (Floats)region->high.quad;
                    found = 1;
                    low = (Floats)region->low.quad;
                }
            }
        }
    }
    /* matching device: an empty statement at the end keeps one return, in front of the loop. */
    asm("");
}
