#include "common.h"
#include "m2c_macros.h"

void func_005E5318(void *arg1, M2C_UNK);            /* static */

void func_005E53A8(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      func_005E53A8(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) - -8));
      func_005E5184(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_005E5318(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
