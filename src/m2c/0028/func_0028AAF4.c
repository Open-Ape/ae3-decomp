#include "common.h"

unsigned long func_0028AAF4(s32 arg0)
{
  s32 var_t7;
  s32 var_v0;
  var_t7 = 1;
  var_v0 = 0;
  loop_1:
  if (var_t7 < arg0)
  {
    var_v0 += 1;
    var_t7 = 1 << var_v0;
    goto loop_1;
  }

  return var_v0;
}
