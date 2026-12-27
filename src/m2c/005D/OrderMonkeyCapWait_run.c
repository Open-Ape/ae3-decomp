#include "common.h"

extern u8 playerStatus[];

/* Looks each frame in the saved game status whether the monkey is caught, and ends the order then. */
int OrderMonkeyCapWait_run(int *p)
{
    return playerStatus[p[28] + 204];
}
