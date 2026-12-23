#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A58F0;

s32 boss_Wall_getStateName(s32 arg0, s32 arg1)
{
  M2C_UNK *new_var3;
  s32 new_var2;
  new_var2 = arg1 * 4;
  new_var2 = arg1;
  if (new_var2 <= 0)
  {
    new_var3 = new_var2 + (&D_006A58F0);
    return *new_var3;
  }
  return 0;
}
