#include "common.h"

void *func_0025ED50(void *arg0, s32 arg1)
{
  s32 temp_t3;
  s32 temp_t6;
  s32 var_t5;
  void *temp_t6_2;
  void *var_v0;
  s32 new_var;
  temp_t3 = *((s32 *) (((s8 *) arg0) + 0xC));
  var_t5 = 0;
  if (temp_t3 > 0)
  {
    loop_1:
    temp_t6 = var_t5 << 6;

    var_t5 = var_t5 + 1;
    temp_t6_2 = temp_t6 + (*((s32 *) (((s8 *) arg0) + 8)));
    new_var = *((s32 *) (((s8 *) temp_t6_2) + 4));
    var_v0 = temp_t6_2;
    if (new_var != arg1)
    {
      if (var_t5 >= temp_t3)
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
