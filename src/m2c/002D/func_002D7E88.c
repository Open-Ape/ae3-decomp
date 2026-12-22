#include "common.h"

void func_002D7E88(s32 arg0, s32 arg1, s32 arg2)
{
  s32 *new_var;
  s32 var_t6;
  var_t6 = 0;
  do
  {
    new_var = arg1 + (var_t6 * 0x10);
    new_var = (s32 *) (((s8 *) new_var) + 8);
    var_t6 += 1;
    *new_var = arg2;
  }
  while (var_t6 < 3);
}
