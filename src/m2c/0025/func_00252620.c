#include "common.h"

s32 func_00252620(s32 arg0, s32 arg1)
{
  s32 var_v0;
  s8 *new_var;
  var_v0 = -1;
  if (arg1 >= 0)
  {
    new_var = ((s8 *) (arg0 + (arg1 * 4))) + 0x4C;
    var_v0 = *(*((s32 **) new_var));
  }
  return var_v0;
}
