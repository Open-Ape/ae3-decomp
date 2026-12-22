#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A31E8;

s32 func_00444168(s32 arg0, s32 arg1)
{
  int new_var2;
  if (arg1 < 0x14)
  {
    return *(arg1 + (&D_006A31E8));
  }
  return 0;
  new_var2 = (new_var2 = arg1) * 4;
  arg1 = new_var2;
}
