#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038DEB0(void **, s32, M2C_UNK, f32, f32, f32); /* extern */

void func_0038DE20(void **arg0, f32 fparg0, f32 fparg1, f32 fparg2)
{
  s32 temp_a1;
  f32 *new_var;
  s32 var_s0;
  var_s0 = 0;
  if ((*((u8 *) (((s8 *) (*arg0)) + 4))) != var_s0)
  {
    var_s0 = 0;
    do
    {
      temp_a1 = var_s0;
      var_s0 += 1;
      new_var = &fparg1;
      func_0038DEB0(arg0, temp_a1, 1, fparg0, *new_var, fparg2);
    }
    while (var_s0 < ((s32) (*((u8 *) (((s8 *) (*arg0)) + 4)))));
  }
}
