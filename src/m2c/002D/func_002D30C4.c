#include "common.h"

void func_002D30C4(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_t6;
  void *temp_t7;
  s32 *new_var;
  var_t6 = 0;
  do
  {
    temp_t7 = arg1 + (var_t6 * 0x10);
    temp_t7 = ((s8 *) temp_t7) + 8;
    var_t6 += 1;
    new_var = (s32 *) temp_t7;
    *new_var = arg2;
  }
  while (var_t6 < 3);
}
