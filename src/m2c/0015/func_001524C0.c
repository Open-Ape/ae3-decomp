#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */
extern M2C_UNK D_00633C18;

s32 *func_001524C0(s32 arg0, void *arg1)
{
  int new_var2;
  s32 new_var3;
  s32 *temp_t6;
  s32 *var_v0;
  s32 var_t4;
  s32 new_var;
  var_t4 = 0;
  new_var2 = var_t4 * 4;
  var_t4 = new_var2;
  loop_1:
  temp_t6 = (var_t4 * 12) + (&D_00633C18);

  new_var = *temp_t6;
  var_t4 += 1;
  var_v0 = temp_t6;
  new_var3 = new_var;
  if (new_var3 != arg1)
  {
    if (!(var_t4 >= 0xA))
    {
      goto loop_1;
    }
    else
    {
      var_v0 = 0;
    }
  }
  return var_v0;
}
