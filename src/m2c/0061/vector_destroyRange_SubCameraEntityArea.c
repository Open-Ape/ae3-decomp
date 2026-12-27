#include "common.h"



/* Would destruct the regions of a second camera; they need no destructor, so it only counts through them. */
void vector_destroyRange_SubCameraEntityArea(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x60;
    }
}
