#include "common.h"



/* Walks over the points of a ribbon without doing anything, since they need no destruction; called when a car's trail
 * is deleted. */
void std_destroyPointers_RibbonSample(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x20;
    }
}
