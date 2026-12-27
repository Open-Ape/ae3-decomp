#include "common.h"

/* Sets the button on or off from the next frame on; a button that may change only once is blocked by it. */
void ButtonTrigger_set(u8 *p, int value)
{
    u8 *q;
    p[20] = value;
    q = *(u8 **)(p + 24);
    if (q[296])
        q[1164] = 1;
}
