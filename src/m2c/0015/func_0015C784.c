#include "common.h"

void func_0015C784(s32 *arg0)
{
  int new_var;
  s32 *var_a0;
  s32 var_t6;
  new_var = 4;
  var_a0 = arg0;
  var_t6 = 0xF;
  do
  {
    if ((*var_a0) != 0)
    {
      *var_a0 = (double) 2;
    }
    if (1)
    {
    }
    new_var = 1;
    var_t6 -= new_var;
    var_a0 += new_var;
  }
  while (var_t6 >= 0);
}
