#include "common.h"

extern s32 D_006496FC;

/* Tells whether START was pressed in this frame; nothing calls it, the test that also knows other builds is used
 * instead. */
s32 strDemo_isStartPressed(void)
{
  int new_var;
  new_var = D_006496FC & 2;
  return new_var != 0;
}
