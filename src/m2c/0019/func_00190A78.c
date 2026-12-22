#include "common.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

s32 func_00190A78(u8 *arg0)
{
  s32 var_a0;
  s32 var_v0;
  int new_var;
  u8 temp_a0;
  int new_var2;
  if (var_v0)
  {
    temp_a0 = *arg0;
    var_v0 = 1;
  }
  else
  {
    temp_a0 = *arg0;
    var_v0 = 1;
  }
  new_var2 = 0xFF;
  if (temp_a0 & 0x80)
  {
    var_a0 = temp_a0 & new_var2;
    var_v0 = 0;
    loop_2:
    if (var_a0 & 0x80)
    {
      var_v0 += (new_var = 1);
      var_a0 = (var_a0 * 2) & 0xFF;
      goto loop_2;
    }

  }
  return var_v0;
}
