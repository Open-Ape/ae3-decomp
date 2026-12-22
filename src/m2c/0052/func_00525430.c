#include "common.h"
#include "m2c_macros.h"

void func_005254BC(void *arg1, M2C_UNK);            /* static */

void func_00525430(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      func_00525430(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_005241CC(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_005254BC(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
