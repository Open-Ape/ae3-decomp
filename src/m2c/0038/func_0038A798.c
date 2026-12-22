#include "common.h"

void func_0038A798(s32 *arg0)
{
  s32 *var_a0;
  int new_var;
  s32 var_t7;
  var_a0 = arg0;
  var_t7 = 0x13;
  *((s32 *) (((s8 *) var_a0) + 0x50)) = 0;
  do
  {
    new_var = 4;
    new_var = 1;
    *var_a0 = 0;
    var_t7 -= new_var;
    var_a0 += new_var;
  }
  while (var_t7 >= 0);
}
