#include "common.h"

/* Would send the robot back to slow driving; the game does not use it, because every attack does this itself. */
void MGSMetalBody_resumeApproach(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0x294)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x23C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x288)) = 4;
}
