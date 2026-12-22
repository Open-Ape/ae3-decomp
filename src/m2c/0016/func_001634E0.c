#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00163280(void *, f32);                 /* extern */
M2C_UNK func_0049E298(s32, s32, f32);               /* extern */

s32 func_001634E0(void *arg0, f32 fparg0)
{
  s8 *new_var;
  s32 temp_v0;
  s32 var_t6;
  s32 var_t6_2;
  if (temp_v0 || arg0)
  {
    temp_v0 = func_001631DC(arg0);
    var_t6 = 2;
  }
  else
  {
    temp_v0 = func_001631DC(arg0);
    var_t6 = 2;
  }
  if (temp_v0 != 2)
  {
    if (temp_v0 == 0)
    {
      var_t6_2 = 1;
      if (!((*((f32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x138))) >= 0.0f))
      {
        var_t6_2 = 0;
      }
      if (!(var_t6_2 & 0xFF))
      {
        func_00163280(arg0, fparg0);
      }
    }
    new_var = (s8 *) arg0;
    func_0049E298(*((s32 *) (new_var + 0x14)), *((s32 *) (new_var + 4)), fparg0);
    var_t6 = 0;
  }
  return var_t6;
}
