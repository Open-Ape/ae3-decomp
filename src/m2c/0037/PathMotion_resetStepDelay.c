#include "common.h"

void Timer_set(f32 *, f32);

/* Makes the path report no movement for the next 0.2 seconds, so that nothing is dragged along by a jump; nobody calls
 * it. */
void PathMotion_resetStepDelay(f32 **p)
{
    f32 *q = *p;
    f32 out[4];
    Timer_set(out, 0.0f);
    q[45] = out[0];
}
