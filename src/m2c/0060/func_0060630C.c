#include "common.h"

void func_0060630C(void *arg0)
{
  u32 var_t6;
  void *temp_t7;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  var_t6 = 0;
  do
  {
    temp_t7 = arg0;
    temp_t7 = temp_t7 + (var_t6 * 4);
    var_t6 += 1;
    *((s32 *) (((s8 *) temp_t7) + 8)) = 0;
  }
  while (var_t6 < 0x20U);
}
