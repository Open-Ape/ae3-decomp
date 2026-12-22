#include "common.h"

s32 func_0033A508(void **arg0, s32 arg1)
{
  s8 *new_var;
  s32 var_v0;
  new_var = (s8 *) (*((void **) (((s8 *) (*arg0)) + 0xFC)));
  var_v0 = arg1;
  if (arg1 >= 0)
  {
    var_v0 = *((s32 *) (((s8 *) ((arg1 * 0x30) + (*((s32 *) (new_var + 0xD0))))) + 0x20));
  }
  return var_v0;
}
