#include "common.h"

extern s32 D_006496FC;

/* Tells whether the triangle button was pressed in this frame; it stops the test song. */
s32 SoundTester_isTrianglePressed(void)
{
  unsigned int new_var;
  new_var = 0x40;
  return (D_006496FC & new_var) != 0;
}
