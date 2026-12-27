#include "common.h"



/* Would destroy the flakes between two pointers; a flake needs nothing, so only the loop is left. */
void vector_destroyPointers_ForceFlake(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x20;
    }
}
