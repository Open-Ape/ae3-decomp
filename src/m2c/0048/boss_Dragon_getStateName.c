#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5498;

s32 boss_Dragon_getStateName(s32 arg0, s32 arg1)
{
  int new_var;
  M2C_UNK new_var2;
  if (arg1 < 0x11)
  {
    new_var = arg1;
    new_var2 = *(new_var + (&D_006A5498));
    return new_var2;
  }
  return 0;
  new_var *= 4;
}
