#include "common.h"



/* Walks over the sound events before their list is freed; they need no cleaning up. */
void vector_destroyPointers_PathSequenceSound(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x30;
    }
}
