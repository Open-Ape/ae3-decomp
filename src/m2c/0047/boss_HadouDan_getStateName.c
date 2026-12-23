#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4CE0;

s32 boss_HadouDan_getStateName(s32 arg0, s32 arg1)
{
  M2C_UNK *new_var;
  if (arg1 <= 0)
  {
    new_var = &D_006A4CE0;
    return *(arg1 + new_var);
    arg1 = arg1 * 4;
  }
  return 0;
}
