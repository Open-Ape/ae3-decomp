#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D9CC(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0038F028(M2C_UNK **, s32, f32);        /* extern */

s32 func_002D2F7C(M2C_UNK **arg0, void *arg1)
{
  s32 temp_t7;
  s32 var_s1;
  short new_var2;
  s32 var_s2;
  void *var_s0;
  int new_var3;
  s8 *new_var;
  var_s0 = arg1;
  var_s1 = 7;
  do
  {
    new_var = (s8 *) var_s0;
    new_var3 = 0x1e;
    func_0038F028(arg0, *((s32 *) (((s8 *) var_s0) + 0)), (f32) (*((s32 *) (new_var + 8))));
    new_var2 = 1;
    temp_t7 = *((s32 *) (((s8 *) var_s0) + 8));
    temp_t7 += new_var2;
    *((s32 *) (((s8 *) var_s0) + 8)) = temp_t7;
    if (!(temp_t7 <= new_var3))
    {
      *((s32 *) (((s8 *) var_s0) + 8)) = new_var3;
      var_s2 = 1;
    }
    else
    {
      var_s2 = 0;
    }
    var_s1 -= new_var2;
    var_s0 += 0x10;
  }
  while (var_s1 >= 0);
  func_0038D9CC(arg0, 8);
  return var_s2;
}
