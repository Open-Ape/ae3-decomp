#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A47F0;

s32 boss_EnemyManager_006A4700_getStateName(s32 arg0, s32 arg1)
{
  int new_var2;
  int new_var;
  M2C_UNK *new_var3;
  new_var = arg1 * 4;
  new_var = arg1;
  if (new_var <= 0)
  {
    new_var3 = &D_006A47F0;
    return *((new_var2 = new_var) + new_var3);
  }
  return 0;
}
