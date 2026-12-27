#include "common.h"

extern s32 D_006496FC;

/* Tells whether the circle button was pressed in this frame; it starts, pauses and resumes the test song. */
s32 SoundTester_isCirclePressed(void)
{
  unsigned int new_var;
  new_var = D_006496FC & 0x200;
  return new_var != 0;
}
