#include "common.h"

extern s32 D_00635470;
extern s32 D_006496F8;

s32 func_00203E10(void)
{
  unsigned long new_var;
  s32 var_v0;
  var_v0 = 0;
  new_var = 0x800;
  if ((((D_00635470 != 2) && (D_006496F8 & 0x400)) && (D_006496F8 & new_var)) && (D_006496F8 & 0x2000))
  {
    var_v0 = 0;
    var_v0 = (D_006496F8 & 0x4000) != var_v0;
  }
  return var_v0;
}
