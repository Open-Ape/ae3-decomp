#include "common.h"

s32 func_0028A4DC(s32 **arg0, s32 arg1)
{
  int new_var;
  s32 *new_var2;
  new_var2 = *arg0;
  if (arg1 < 0x800)
  {
    return *((s32 *) (((s8 *) (*((void **) (((s8 *) ((*new_var2) + (arg1 * 0x10))) + (new_var = 8))))) + 0x2C));
  }
  return 0;
}
