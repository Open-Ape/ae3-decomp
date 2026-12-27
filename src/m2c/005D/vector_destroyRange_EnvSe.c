#include "common.h"



/* Walks over the sounds before their list is freed; there is nothing to destroy in them. */
void vector_destroyRange_EnvSe(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x70;
    }
}
