#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C3D8(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0023C8D0(s32, M2C_UNK, M2C_UNK, f32);  /* extern */
s32 func_0023CAA4(s32, M2C_UNK);                    /* extern */
f32 func_0023CAC8(s32, M2C_UNK);                    /* extern */
M2C_UNK func_00268B04(void *, f32);                 /* extern */
void *func_0027E470();                              /* extern */
extern f32 D_00635488;

void func_0027EC14(s32 arg0, void *arg1)
{
  s32 temp_s0;
  long new_var;
  void *temp_v0;
  temp_v0 = func_0027E470(arg0, arg1);
  if (temp_v0 != 0)
  {
    temp_s0 = *((s32 *) (((s8 *) temp_v0) + 0xFC));
    if (func_0023CAA4(temp_s0, 0) < 0)
    {
      func_0023C3D8(temp_s0, arg0 + 0x60, 0);
    }
    else
    {
      new_var = temp_s0;
      func_0023C8D0(new_var, 1, 0, D_00635488);
    }
    func_00268B04(temp_v0, func_0023CAC8(temp_s0, 0));
  }
}
