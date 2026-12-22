#include "common.h"

s32 func_003709D4();                                /* extern */
s32 func_00370A08(s8 *, s32);                       /* extern */

s32 func_00370A6C(s8 *arg0, s32 arg1, s32 arg2)
{
  s32 temp_a1;
  s32 temp_v0;
  s32 temp_v0_2;
  s32 var_s0;
  s8 *var_s1;
  var_s0 = arg2;
  var_s1 = arg0;
  temp_v0 = func_003709D4(arg0, arg1);
  temp_a1 = var_s0;
  var_s1 = (var_s1 != 0) ? (var_s1 + temp_v0) : (var_s1);
  var_s0 = temp_v0 + 1;
  if (var_s1 != 0)
  {
    *var_s1 = 0x20;
    var_s1 += 1;
  }
  temp_v0_2 = func_00370A08(var_s1, temp_a1);
  var_s0 += temp_v0_2;
  var_s1 = (var_s1 != 0) ? (&var_s1[temp_v0_2]) : (var_s1);
  var_s0 += 1;
  if (var_s1 != 0)
  {
    if (var_s0)
    {
      *var_s1 = 0xA;
    }
    else
    {
      *var_s1 = 0xA;
    }
  }
  return var_s0;
}
