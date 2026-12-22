#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_0019A934(u8 *arg0)
{
  s32 var_a0;
  s32 var_v0;
  u8 temp_a0;
  if (arg0)
  {
    temp_a0 = *arg0;
    var_v0 = (var_v0 = 1);
  }
  else
  {
    temp_a0 = *arg0;
    var_v0 = (var_v0 = 1);
  }
  if (temp_a0 & 0x80)
  {
    var_a0 = 0xFF;
    var_a0 = temp_a0 & var_a0;
    var_v0 = 0;
    loop_2:
    if (var_a0 & 0x80)
    {
      var_v0 += 1;
      var_a0 = (var_a0 * 2) & 0xFF;
      goto loop_2;
    }

  }
  return var_v0;
}
