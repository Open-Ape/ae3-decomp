#include "common.h"
#include "m2c_macros.h"

u8 *func_0036EDAC();       /* extern */
M2C_UNK func_00512334();              /* extern */
extern M2C_UNK D_006EC5B0;
extern M2C_UNK D_006EC600;

void func_0051393C(u8 *arg0, s32 arg1, u8 *arg2)
{
  s32 new_var;
  s32 var_s0;
  u8 *temp_v0;
  u8 *var_s1;
  var_s0 = arg1;
  var_s1 = arg0;
  func_00512334(arg0, arg2);
  var_s0 = var_s0 << 6;
  new_var = var_s0;
  temp_v0 = func_0036EDAC(new_var, &D_006EC600, &D_006EC5B0);
  ;
  *((s32 *) (((s8 *) var_s1) + 0xC)) = ((u32) temp_v0) + ((u32) var_s0);
  *((u8 **) (((s8 *) var_s1) + 8)) = temp_v0;
  *((u8 **) (((s8 *) var_s1) + 4)) = temp_v0;
  return;
}
