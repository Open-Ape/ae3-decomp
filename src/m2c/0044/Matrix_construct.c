#include "common.h"

/* Empty delay loop: the five nops inside the loop are the assembler's r5900 short-loop padding. */
void Matrix_construct(void *matrix)
{
    s32 i = 3;
    while (i--) {
    }
}
