#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0044E280(s32);                        /* extern */
M2C_UNK func_004FE6DC(s32, s32, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK *malloc(s32);                               /* extern */
extern s32 (*D_006AF178)(M2C_UNK **, s32);

M2C_UNK *func_004FEB2C(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  M2C_UNK *var_s0;
  M2C_UNK *var_v0;
  s32 temp_s0;
  if (arg1 != 0)
  {
    temp_s0 = arg1 * 0x10;
    var_v0 = malloc(temp_s0);
    if (var_v0 == 0)
    {
      var_v0 = func_0044E280(temp_s0);
    }
    var_s0 = var_v0;
  }
  else
  {
    var_s0 = 0;
  }
  func_004FE6DC(arg2, arg3, var_s0, 0);
  return var_s0;
}
