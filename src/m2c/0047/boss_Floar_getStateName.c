#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4FE0;

s32 boss_Floar_getStateName(s32 arg0, s32 arg1)
{
  s32 new_var;
  if (arg1 <= 0)
  {
    new_var = new_var * 4;
    return *(arg1 + (&D_006A4FE0));
  }
  if (arg1)
  {
    return 0;
  }
  else
  {
    return 0;
  }
}
