#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A3FA8;

s32 func_0045686C(s32 arg0, s32 arg1)
{
  int new_var;
  if (arg1 < 3)
  {
    new_var = arg1;
    return *(new_var + (&D_006A3FA8));
    new_var = new_var * 4;
  }
  return 0;
}
