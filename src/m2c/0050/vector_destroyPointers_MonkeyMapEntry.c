#include "common.h"



/* Destroys the monkey entries between two pointers; there is nothing to do for them. */
void vector_destroyPointers_MonkeyMapEntry(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x30;
    }
}
