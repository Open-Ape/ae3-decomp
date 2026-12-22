#include "common.h"

s32 *func_003A9448(s32);                            /* extern */
s32 func_003A9458(s32);                             /* extern */
s32 func_003A9660(s32);                             /* extern */
s32 func_003A9670();                                /* extern */

s32 func_003AF348(s32 arg0, s32 arg1)
{
  int new_var;
  s32 new_var2;
  s32 temp_v0;
  s32 var_t7;
  new_var2 = func_003A9670(arg0);
  var_t7 = 1;
  if (new_var2 != 0)
  {
    temp_v0 = func_003A9660(arg0);
    var_t7 = func_003A9458(temp_v0) != 0;
    new_var = var_t7;
    var_t7 = 1;
    if (new_var)
    {
      if (1)
      {
        *func_003A9448(temp_v0) = arg1;
        var_t7 = 0;
      }
    }
  }
  return var_t7;
}
