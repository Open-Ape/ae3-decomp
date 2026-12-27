#include "common.h"

/* Called once on connection to the motion machine; keeps the machine for the controller and for its embedded signal
 * listener. */
s32 enemy_EventMotion_start(void *arg0, s32 arg1)
{
  *((s32 *) (((s8 *) arg0) + 0x1C)) = (*((s32 *) (((s8 *) arg0) + 0x14)) = arg1);
  *((void **) (((s8 *) arg0) + 0x20)) = arg0;
  return 0;
}
