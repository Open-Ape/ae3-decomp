#include "common.h"
#include "m2c_macros.h"

void func_005B7448(void *arg1, M2C_UNK);            /* static */

void func_005B73DC(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      func_005B73DC(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_005B7194(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_005B7448(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
