#include "common.h"
#include "m2c_macros.h"

void *func_0026345C();                              /* extern */
M2C_UNK func_0050FCD8(void *, s32, void *);         /* extern */
M2C_UNK func_005113B8(s32, void *, void *);         /* extern */

s32 func_00263480(void *arg0, s32 arg1, void *arg2)
{
  void *new_var;
  s32 temp_t6;
  void *temp_s1;
  void *temp_v0;
  temp_v0 = func_0026345C(arg0, arg1);
  temp_s1 = temp_v0;
  temp_t6 = *((s32 *) (((s8 *) temp_v0) + 0x28));
  *((f32 *) (((s8 *) arg0) + 0x4C)) = (f32) (*((f32 *) (((s8 *) arg2) + 0x30)));
  new_var = temp_v0 + 0x20;
  if (temp_t6 != (*((s32 *) (((s8 *) temp_v0) + 0x2C))))
  {
    if (temp_t6 != 0)
    {
      func_005113B8(temp_t6, arg2, arg2);
    }
    if (arg2)
    {
      *((s32 *) (((s8 *) temp_s1) + 0x28)) = (s32) ((*((s32 *) (((s8 *) temp_s1) + 0x28))) + 0x40);
    }
    else
    {
      *((s32 *) (((s8 *) temp_s1) + 0x28)) = (s32) ((*((s32 *) (((s8 *) temp_s1) + 0x28))) + 0x40);
    }
  }
  else
  {
    func_0050FCD8(new_var, temp_t6, arg2);
  }
  return 1;
}
