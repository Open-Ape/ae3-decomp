#include "common.h"

extern int D_00696FC8;
void ipuQueue_open(void);

/* Makes the queue of the picture decoder ready when its first user comes and counts how many use it. */
void MovieSystem_openIpuQueue(void)
{
    if (!D_00696FC8)
        ipuQueue_open();
    ++D_00696FC8;
}
