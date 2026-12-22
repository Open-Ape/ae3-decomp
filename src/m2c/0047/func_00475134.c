#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4CD8;

s32 func_00475134(s32 arg0, s32 arg1)
{
  int new_var;
  new_var = new_var * 4;
  new_var = arg1;
  if (arg1 <= 0)
  {
    return *(new_var + (&D_006A4CD8));
  }
  return 0;
}
