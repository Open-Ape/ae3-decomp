#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5150;

s32 boss_ThrowObject_006A5110_getStateName(s32 arg0, s32 arg1)
{
  int new_var;
  M2C_UNK *new_var2;
  new_var = arg1;
  if (new_var <= 0)
  {
    new_var2 = new_var + (&D_006A5150);
    return *new_var2;
  }
  return 0;
  new_var = new_var * 4;
}
