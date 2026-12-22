#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D498();                   /* extern */
M2C_UNK *func_0041B800();                    /* extern */
extern M2C_UNK *D_00649680;

void func_00255CA0(void)
{
  M2C_UNK *new_var;
  u8 localArea[0x10];
  M2C_UNK *temp_v0;
  M2C_UNK *var_s0;
  if (1)
  {
    if (temp_v0)
    {
      temp_v0 = func_0041B800(0x14);
      *((M2C_UNK **) (((s8 *) temp_v0) - -0)) = 0;
      var_s0 = temp_v0;
      func_0036D498(((u8 *) temp_v0) + 4);
      *((s32 *) (((s8 *) var_s0) + 8)) = 0;
      D_00649680 = var_s0;
      *((s32 *) (((s8 *) var_s0) + 0xC)) = 0;
    }
    else
    {
      temp_v0 = func_0041B800(0x14);
      *((M2C_UNK **) (((s8 *) temp_v0) - -0)) = 0;
      var_s0 = temp_v0;
      func_0036D498(((u8 *) temp_v0) + 4);
      *((s32 *) (((s8 *) var_s0) + 8)) = 0;
      D_00649680 = var_s0;
      *((s32 *) (((s8 *) var_s0) + 0xC)) = 0;
    }
  }
  new_var = var_s0;
  *((s32 *) (((s8 *) new_var) + 0x10)) = 0;
  return;
}
