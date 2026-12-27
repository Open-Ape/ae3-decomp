#include "common.h"



/* Walks over the spans before their list is freed; they need no cleaning up. */
void vector_destroyPointers_PathSequenceSpan(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x30;
    }
}
