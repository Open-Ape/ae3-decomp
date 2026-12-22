#include "common.h"

s32 func_0052B6A8(void *arg0, s32 arg1)
{
  s32 temp_t7;
  s32 var_v0;
  int new_var;
  temp_t7 = *((s32 *) (((s8 *) arg0) + 0x1B0));
  var_v0 = temp_t7 + (arg1 << 5);
  if (temp_t7 == 0)
  {
    if (new_var)
    {
      new_var = 0;
      var_v0 = new_var;
    }
    else
    {
      new_var = 0;
      var_v0 = new_var;
    }
  }
  return var_v0;
}
