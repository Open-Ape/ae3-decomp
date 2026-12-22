#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_001AE848(u8 *arg0)
{
  int var_a0;
  s32 var_v0;
  u8 temp_a0;
  int new_var;
  if (new_var)
  {
    temp_a0 = *arg0;
    var_v0 = 1;
    new_var = 0xFF;
  }
  else
  {
    temp_a0 = *arg0;
    var_v0 = 1;
    new_var = 0xFF;
  }
  if (temp_a0 & 0x80)
  {
    var_a0 = temp_a0 & new_var;
    var_v0 = 0;
    loop_2:
    if (var_a0 & 0x80)
    {
      var_v0 += 1;
      var_a0 = (var_a0 * 2) & new_var;
      goto loop_2;
    }

  }
  return var_v0;
}
