#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252DFC(s32, M2C_UNK);                /* extern */
s32 func_00252E1C(s32 *);                           /* extern */
M2C_UNK func_0050C42C(s32 *);                       /* extern */

void func_00255498(s32 **arg0)
{
  s32 *temp_t7;
  s32 *new_var;
  s32 *new_var3;
  s32 temp_t6;
  s32 *new_var4;
  temp_t7 = (new_var4 = *arg0);
  new_var3 = temp_t7;
  temp_t6 = *temp_t7;
  if (temp_t6 == 3)
  {
    func_0050C42C(temp_t7);
    return;
  }
  if ((double) ((*new_var3) == 1))
  {
    s32 **new_var2;
    new_var = temp_t7;
    func_00252DFC(func_00252E1C(new_var3 = new_var), 1);
 do { new_var2 = arg0; *(*new_var2) = 2; } while (0);
  }
}
