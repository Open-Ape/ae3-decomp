#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038F440(void **, s32, f32);           /* extern */

void func_0038F3CC(void **arg0, f32 fparg0)
{
  s32 temp_a1;
  s32 var_s0;
  void **new_var;
  new_var = arg0;
  var_s0 = 0;
  if ((*((u8 *) (((s8 *) (*new_var)) + 4))) != var_s0)
  {
    new_var = new_var;
    var_s0 = 0;
    do
    {
      temp_a1 = var_s0;
      var_s0 += 1;
      func_0038F440(new_var, temp_a1, fparg0);
    }
    while (var_s0 < ((s32) (*((u8 *) (((s8 *) (*new_var)) + 4)))));
  }
}
