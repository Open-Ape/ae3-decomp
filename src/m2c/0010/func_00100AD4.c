#include "common.h"

s32 func_00100AD4(void *arg0, s32 arg1)
{
  int new_var;
  s32 var_t5;
  u16 temp_t7;
  int var_t7;
  void *var_a0;
  new_var = arg1 & 0xFFFF;
  var_t5 = 0;
  temp_t7 = *((u16 *) (((s8 *) ((arg0 + (*((s32 *) (((s8 *) arg0) + 0x18)))) + arg1)) + 6));
  var_a0 = arg0 + (*((s32 *) (((s8 *) arg0) + 0x14)));
  if (temp_t7 != 0)
  {
    var_t7 = temp_t7 * 4;
    loop_2:
    var_a0 += var_t7;

    if ((*((u16 *) (((s8 *) var_a0) + 2))) == new_var)
    {
      var_t7 = *((u16 *) (((s8 *) var_a0) + 0));
      var_t5 += 1;
      goto loop_2;
    }
    return var_t5;
  }
  return 0;
}
