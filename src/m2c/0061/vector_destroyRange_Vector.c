#include "common.h"

/* Destroys the points behind the new end of a vector; vectors need no destructor, so only the empty loop is left. */
void vector_destroyRange_Vector(s32 arg0, s32 arg1)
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
      temp_t7 = var_a0 + 0x10;
      var_a0 = temp_t7;
    }
    while (temp_t7 != arg1);
    sp0 = temp_t7;
  }
}
