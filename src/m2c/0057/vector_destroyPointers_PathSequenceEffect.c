#include "common.h"



/* Walks over the effect events before their list is freed; they need no cleaning up. */
void vector_destroyPointers_PathSequenceEffect(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x50;
    }
}
