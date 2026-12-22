#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038FA44(void **, s32, s32, f32);      /* extern */

void func_0038F9C8(void **arg0, s32 arg1, f32 fparg0)
{
  s32 temp_a1;
  s32 var_s0;
  if ((*((u8 *) (((s8 *) (*arg0)) + 4))) != (var_s0 = 0))
  {
    var_s0 = 0;
    do
    {
      temp_a1 = var_s0;
      var_s0 += 1;
      func_0038FA44(arg0, temp_a1, arg1, fparg0);
    }
    while (var_s0 < ((s32) (*((u8 *) (((s8 *) (*arg0)) + 4)))));
  }
}
