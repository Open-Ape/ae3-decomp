#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0050C6DC(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0050CB30(s32);                         /* extern */

void func_00256334(void **arg0)
{
  void **new_var3;
  void *new_var;
  void *temp_s0;
  s32 new_var2;
  temp_s0 = *arg0;
  new_var3 = &temp_s0;
  if ((*new_var3) != 0)
  {
    new_var2 = *((s32 *) (((s8 *) temp_s0) + 4));
    new_var = temp_s0 + 4;
    func_0050C6DC(new_var2, *((s32 *) (((s8 *) temp_s0) + 8)), 0);
    func_0050CB30(new_var);
    func_0041A3B0(temp_s0);
  }
}
