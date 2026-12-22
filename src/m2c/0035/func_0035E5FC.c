#include "common.h"

s32 *func_0035E744();                               /* extern */

s32 func_0035E5FC(u32 arg0, s32 arg1)
{
  unsigned int new_var2;
  int new_var;
  new_var = arg1 & 0xFF;
  new_var2 = arg0;
  arg0 = (double) 0;
  if (new_var2 < 2U)
  {
    if (1)
    {
      *((s8 *) (((s8 *) func_0035E744()) + 0x370)) = (s8) new_var;
    }
    arg0 = 1;
  }
  return arg0;
}
