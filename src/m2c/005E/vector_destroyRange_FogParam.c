#include "common.h"



/* Library code: would destroy a range of fog settings; they have nothing to clean up, so only the loop is left. */
void vector_destroyRange_FogParam(u8 *a, u8 *b, int tag)
{
    while (a != b) {
        a += 0x40;
    }
}
