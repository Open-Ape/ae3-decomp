#include "common.h"

void func_004C9428(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    do
    {
      func_004C9428(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_006271F8(var_s1 + 0x14);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_004C98D8(temp_a0, 1);
    }
    while (((0, temp_s0)) != 0);
  }
}
