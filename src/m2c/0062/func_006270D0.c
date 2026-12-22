#include "common.h"
#include "m2c_macros.h"

void *func_004CDE24(M2C_UNK *, s32, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00626F38(void **, void *, M2C_UNK *);  /* extern */

void func_006270D0(void **arg0, M2C_UNK *arg1, s32 arg2, M2C_UNK *arg3)
{
  void **new_var;
  void **new_var2;
  new_var = arg0;
  new_var2 = new_var;
  func_00626F38(new_var2, func_004CDE24(*(new_var = &arg1), (*new_var) + arg2, arg3, 0), arg3);
}
