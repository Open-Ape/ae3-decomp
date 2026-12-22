#include "common.h"

s32 func_0024F010(void *arg0)
{
  int new_var;
  int new_var2;
  s32 temp_t4;
  s32 var_t5;
  s32 var_v0;
  void *temp_t7;
  temp_t4 = *((s32 *) (((s8 *) arg0) + 0x10));
  var_t5 = 0;
  if (temp_t4 > 0)
  {
    loop_2:
    var_v0 = var_t5;

    new_var = var_t5 * 0xC;
    temp_t7 = new_var + (*((s32 *) (((s8 *) arg0) + 0x34)));
 new_var2 = 0; do { var_t5 += 1; } while (new_var2);
    if ((*((s32 *) (((s8 *) temp_t7) + 8))) != new_var2)
    {
      if (var_t5 >= temp_t4)
      {
        goto block_4;
      }
      goto loop_2;
    }
  }
  else
  {
    block_4:
    var_v0 = -1;

  }
  return var_v0;
}
