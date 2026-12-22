#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038EC34(M2C_UNK **, s32, f32, f32);   /* extern */

void func_0038EBB8(M2C_UNK **arg0, f32 fparg0, f32 fparg1)
{
  s32 temp_a1;
  s32 var_s0;
  var_s0 = 0;
  if ((*((u8 *) (((s8 *) (*arg0)) + 4))) != var_s0)
  {
    var_s0 = var_s0;
    do
    {
      temp_a1 = var_s0;
      var_s0 += 1;
      func_0038EC34(arg0, temp_a1, fparg0, fparg1);
    }
    while (var_s0 < ((s32) (*((u8 *) (((s8 *) (*arg0)) + 4)))));
  }
}
