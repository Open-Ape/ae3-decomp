#include "common.h"
#include "m2c_macros.h"

s32 func_004CDE24(M2C_UNK *, void *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00626F38(s32 *, s32, M2C_UNK *);       /* extern */
s32 strlen(M2C_UNK *);                              /* extern */

void func_00627128(s32 *arg0, M2C_UNK *arg1, M2C_UNK *arg2)
{
  M2C_UNK **new_var;
  s32 new_var2;
  void *var_a1;
  if (arg1 != 0)
  {
    new_var2 = strlen(arg1);
    var_a1 = arg1;
    var_a1 = var_a1 + new_var2;
  }
  else
  {
    var_a1 = 0;
  }
  new_var = &arg2;
  func_00626F38(arg0, func_004CDE24(arg1, var_a1, *new_var, 0), *new_var);
}
