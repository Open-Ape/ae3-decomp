#include "common.h"

extern s32 D_006496FC;

/* Has the circle button of the first controller just been pressed; nothing calls it. */
s32 textMemory_isCirclePressed(void)
{
  int new_var;
  return (new_var = D_006496FC & 0x200) != 0;
}
