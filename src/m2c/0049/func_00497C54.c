#include "common.h"

void func_00497C54(void *arg0)
{
  s32 temp_t7;
  s8 *new_var;
  s32 var_t6;
  var_t6 = 0;
  new_var = (s8 *) arg0;
  temp_t7 = *((s32 *) (new_var + 0xC0));
  if (temp_t7 > 0)
  {
    do
    {
      var_t6 += 1;
    }
    while (var_t6 < temp_t7);
  }
}
