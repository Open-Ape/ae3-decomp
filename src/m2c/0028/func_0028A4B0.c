#include "common.h"

s32 func_0028A4B0(s32 **arg0, s32 arg1)
{
  s32 *new_var2;
  s8 *new_var;
  new_var2 = *arg0;
  if (arg1 < 0x800)
  {
    new_var = ((s8 *) ((*new_var2) + (arg1 * 0x10))) + 4;
    return *((s32 *) (((s8 *) (*((void **) new_var))) + 0x48));
  }
  return 0;
}
