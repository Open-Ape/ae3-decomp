#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */

void func_00256248(M2C_UNK **arg0, M2C_UNK *arg1)
{
  u8 localArea[0x10];
  M2C_UNK **var_s0;
  int new_var;
  M2C_UNK *temp_v0;
  M2C_UNK *var_s1;
  var_s0 = arg0;
  var_s1 = arg1;
  new_var = 0;
 do { temp_v0 = func_0041B800(0x10); } while (new_var);
  *var_s0 = temp_v0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = new_var;
  *((s32 *) (((s8 *) temp_v0) + 8)) = new_var;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = new_var;
  *((M2C_UNK **) (((s8 *) temp_v0) + 0)) = var_s1;
  return;
}
