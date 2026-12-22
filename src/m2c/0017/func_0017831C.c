#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);  /* extern */

s32 func_0017831C(s32 arg0, u8 *arg1)
{
  s32 var_a1;
  s32 var_v0;
  u8 temp_a1;
  int new_var;
  if (var_v0)
  {
    temp_a1 = *arg1;
    var_v0 = 1;
  }
  else
  {
    temp_a1 = *arg1;
    var_v0 = 1;
  }
  if (temp_a1 & 0x80)
  {
    new_var = 0xFF;
    var_a1 = temp_a1 & new_var;
    var_v0 = 0;
    loop_2:
    if (var_a1 & 0x80)
    {
      var_v0 += 1;
      var_a1 = (var_a1 * 2) & 0xFF;
      goto loop_2;
    }

  }
  return var_v0;
}
