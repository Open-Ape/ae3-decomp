#include "common.h"

s32 func_0025DBB4(s32 arg0, s32 arg1)
{
  int new_var;
  s32 var_v0;
  void *temp_a1;
  new_var = arg0 + 8;
  temp_a1 = (arg1 * 4) + new_var;
  var_v0 = 0;
  if ((*((s32 *) (((s8 *) temp_a1) + 0))) != (-1))
  {
    var_v0 = *((s32 *) (((s8 *) temp_a1) + 0x40));
  }
  return var_v0;
}
