#include "common.h"

/* Destroys the monkey entries between two iterators; there is nothing to do for them. */
void vector_destroyRange_MonkeyMapEntry(s32 arg0, s32 arg1)
{
  volatile unsigned int sp0;
  s32 temp_t7;
  s32 var_a0;
  var_a0 = arg0;
  sp0 = var_a0;
  if (var_a0 != arg1)
  {
    do
    {
      temp_t7 = var_a0 + 0x30;
      var_a0 = temp_t7;
    }
    while (temp_t7 != arg1);
    sp0 = temp_t7;
  }
}
