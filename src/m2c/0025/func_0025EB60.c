#include "common.h"

void *func_0025EB60(void *arg0, s32 arg1)
{
  s32 var_t4;
  int new_var;
  s32 temp_t3;
  void *temp_t7;
  void *var_v0;
  temp_t3 = *((s32 *) (((s8 *) arg0) + 4));
  var_t4 = 0;
  if (0 < temp_t3)
  {
    loop_1:
    temp_t7 = (var_t4 * 0xD0) + (*((s32 *) (((s8 *) arg0) + 0)));

    new_var = (*((s32 *) (((s8 *) temp_t7) + 4))) != arg1;
    var_t4 += 1;
    var_v0 = temp_t7;
    if (new_var)
    {
      if (var_t4 >= temp_t3)
      {
        goto block_3;
      }
      goto loop_1;
    }
  }
  else
  {
    block_3:
    var_v0 = 0;

  }
  return var_v0;
}
