#include "common.h"



/* Destroys the joint turns of a range; they need no cleaning up, so only an empty loop is left. */
void vector_destroyRange_JointTurn(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x50;
    }
}
