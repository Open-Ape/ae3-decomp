#include "common.h"
#include "m2c_macros.h"

M2C_UNK Scene_HemiSphLight_copy_construct(s32, s32);

s32 func_0051DD70(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_s0;
  s32 var_s1;
  s32 var_v0;
  unsigned long long new_var;
  var_v0 = arg2;
  if (arg0 != arg1)
  {
    var_s0 = arg2;
    var_s1 = arg0;
    new_var = arg1;
    do
    {
      if (var_s0 != 0)
      {
        Scene_HemiSphLight_copy_construct(var_s0, var_s1);
      }
      var_s1 += 0x70;
      var_s0 += 0x70;
    }
    while (var_s1 != new_var);
    var_v0 = var_s0;
  }
  return var_v0;
}
