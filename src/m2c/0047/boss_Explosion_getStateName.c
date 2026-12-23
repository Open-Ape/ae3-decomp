#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5160;

s32 boss_Explosion_getStateName(s32 arg0, s32 arg1)
{
  int new_var3;
  M2C_UNK *new_var2;
  arg1 = arg1;
  new_var3 = arg1 <= 0;
  if (new_var3)
  {
    new_var2 = arg1 + (&D_006A5160);
    arg1 = arg1 * 4;
    return *new_var2;
  }
  return 0;
}
