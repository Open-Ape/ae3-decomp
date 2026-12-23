#include "common.h"

void func_0050B2C4();

void func_0050B4A4(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      func_0050B4A4(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_0050B274(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_0050B2C4(temp_a0, 1);
    }
    while (((0, temp_s0)) != 0);
  }
}
