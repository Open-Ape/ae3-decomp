#include "common.h"

/* Would destroy the points left behind after a range was removed; points need nothing for that, so only the loop is
 * left. */
void vector_destroyRange_ZonePoint(s32 arg0, s32 arg1)
{
  volatile int sp0;
  s32 temp_t7;
  s32 var_a0;
  var_a0 = arg0;
  sp0 = var_a0;
  if (var_a0 != arg1)
  {
    do
    {
      temp_t7 = var_a0 - -0x10;
      var_a0 = temp_t7;
    }
    while (temp_t7 != arg1);
    sp0 = temp_t7;
  }
}
