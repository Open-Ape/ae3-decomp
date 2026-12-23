#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A49B0;

s32 boss_LightCtrl_getStateName(s32 arg0, s32 arg1)
{
  M2C_UNK *new_var2;
  int new_var;
  M2C_UNK *new_var4;
  int *new_var3;
 do { new_var = arg1; new_var3 = &new_var; if (new_var <= 0) { new_var4 = (*new_var3) + (&D_006A49B0); new_var = arg1 * 4; new_var2 = new_var4; return *new_var2; } } while (0);
  return 0;
}
