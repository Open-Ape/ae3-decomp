#include "common.h"

/* Resets both the start and the cursor to the profile's sequence text when the encounter sequence begins. */
s32 GroundBehavior_onEncounteredSequence(void *arg0)
{
  s32 temp_t7;
  temp_t7 = (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x10))) + 0x1A0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = temp_t7;
  *((s32 *) (((s8 *) arg0) + 0x10)) = temp_t7;
  return 0;
}
