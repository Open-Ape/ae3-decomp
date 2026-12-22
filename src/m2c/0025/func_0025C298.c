#include "common.h"

void *func_0025C298(void *arg0, s32 arg1)
{
  s32 temp_t3;
  s32 var_t4;
  s32 new_var;
  int new_var2;
  void *temp_t6;
  void *var_v0;
  temp_t3 = *((s32 *) (((s8 *) arg0) + 0));
  var_t4 = 0;
  if (temp_t3 > 0)
  {
    loop_2:
    temp_t6 = (*((s32 *) (((s8 *) arg0) + 4))) + (var_t4 * 0x70);

    var_t4 += 1;
    new_var2 = (*((s32 *) (((s8 *) temp_t6) + 0x40))) != arg1;
    var_v0 = temp_t6;
    if (new_var2)
    {
      new_var = var_t4;
      if (new_var >= temp_t3)
      {
        goto block_4;
      }
      goto loop_2;
    }
  }
  else
  {
    block_4:
    var_v0 = 0;

  }
  return var_v0;
}
