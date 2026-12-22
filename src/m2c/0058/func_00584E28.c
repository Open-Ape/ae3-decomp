#include "common.h"

void func_00584E28(s32 *arg0)
{
  s32 *var_a0;
  int new_var;
  u32 var_t6;
  new_var = 4;
  var_a0 = arg0;
  var_t6 = 0;
  do
  {
    *var_a0 = 0;
    new_var = 1;
    var_t6 += new_var;
    var_a0 += new_var;
  }
  while (var_t6 < 6U);
}
