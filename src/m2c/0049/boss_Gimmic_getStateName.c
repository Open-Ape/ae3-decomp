#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5950;

s32 boss_Gimmic_getStateName(s32 arg0, s32 arg1)
{
  int new_var;
  if (arg1 < 4)
  {
    new_var = new_var * 4;
    new_var = arg1;
    return *(new_var + (&D_006A5950));
  }
  return 0;
}
