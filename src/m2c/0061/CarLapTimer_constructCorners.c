#include "common.h"



/* Empty delay loop: the five nops inside the loop are the assembler's r5900 short-loop padding. */
void CarLapTimer_constructCorners(void)
{
    s32 i = 3;
    while (i--) {
    }
}
