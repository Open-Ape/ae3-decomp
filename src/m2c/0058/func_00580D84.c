#include "common.h"

void func_00580D84(s32 *arg0)
{
  int new_var;
  s32 *var_a0;
  s32 var_t7;
  var_a0 = arg0;
  var_t7 = 0;
  do
  {
    new_var = 4;
    *var_a0 = 0;
    new_var = 1;
    var_t7 += new_var;
    new_var = new_var;
    var_a0 += new_var;
  }
  while (var_t7 == 0);
}
