#include "common.h"

void func_005B84B0(void *arg0)
{
  s32 *var_t6;
  s32 var_t5;
  int new_var;
  *((s32 *) (((s8 *) arg0) + 0)) = 0;
  var_t5 = 3;
  var_t6 = arg0 + 4;
  new_var = 4;
  new_var = 1;
  do
  {
    *var_t6 = 0;
    var_t5 -= new_var;
    var_t6 += new_var;
  }
  while (var_t5 != (-new_var));
  *((s32 *) (arg0 + 0x14)) = 0;
}
