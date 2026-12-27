#include "common.h"

/* Would destroy the flakes between two places of the list; a flake needs nothing, so only the loop is left. */
void vector_destroyRange_ForceFlake(s32 arg0, s32 arg1)
{
  volatile int sp0;
  s32 var_a0;
  s32 temp_t7;
  var_a0 = arg0;
  sp0 = var_a0;
  if (var_a0 != arg1)
  {
    do
    {
      temp_t7 = var_a0 + 0x20;
      var_a0 = temp_t7;
    }
    while (temp_t7 != arg1);
    sp0 = temp_t7;
  }
}
