#include "common.h"



/* Would destroy the points of a range; points need nothing for that, so only the loop is left. */
void vector_destroyPointers_ZonePoint(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x10;
    }
}
