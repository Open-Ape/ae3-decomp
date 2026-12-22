#include "common.h"

s32 func_005F9040(s32 arg0)
{
  s32 var_t5;
  s32 var_v0;
  void *temp_t7;
  var_t5 = 0;
  loop_1:
  temp_t7 = arg0 + (var_t5 * 0x2E0);

  var_t5 += 1;
  var_v0 = 1;
  if ((*((u8 *) (((s8 *) temp_t7) + 0x130))) == 0)
  {
    if (var_t5 >= 4)
    {
      var_v0 = 0;
    }
    else
    {
      goto loop_1;
    }
  }
  return var_v0;
}
