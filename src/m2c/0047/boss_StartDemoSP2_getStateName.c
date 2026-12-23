#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4F48;

s32 boss_StartDemoSP2_getStateName(s32 arg0, s32 arg1)
{
  M2C_UNK new_var3;
  int new_var;
  int new_var2;
  new_var2 = 4;
  if (arg1 <= 0)
  {
    new_var = arg1;
    new_var3 = *(new_var + (&D_006A4F48));
    new_var = new_var * new_var2;
    return new_var3;
  }
  return 0;
}
