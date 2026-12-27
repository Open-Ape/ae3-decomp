#include "common.h"

/* Switches the lock on the target on or off; off also starts the half second again that the next lock takes. */
void RobotHud_setLocked(u8 *p, u8 flag)
{
    p[4] = flag;
    if (flag)
        *(f32 *)(p + 8) = 0;
    else {
        *(f32 *)(p + 8) = 0.5f;
        *(int *)(p + 12) = 0;
    }
}
