#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362DA4(s32, f32);                    /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_0025AB98(void *arg0)
{
  s32 new_var;
  f32 temp_f1;
  f32 temp_f1_2;
  f32 temp_f2;
  if (((*((u8 *) (((s8 *) arg0) + 0x44))) != 0) && (func_0037052C(*((s32 *) (((s8 *) arg0) + 0x30))) & 0xFF))
  {
    if (arg0)
    {
      temp_f1 = *((f32 *) (((s8 *) arg0) + 0x40));
      temp_f2 = (*((f32 *) (((s8 *) arg0) + 0x38))) + temp_f1;
      *((f32 *) (((s8 *) arg0) + 0x38)) = temp_f2;
    }
    else
    {
      temp_f1 = *((f32 *) (((s8 *) arg0) + 0x40));
      temp_f2 = (*((f32 *) (((s8 *) arg0) + 0x38))) + temp_f1;
      *((f32 *) (((s8 *) arg0) + 0x38)) = temp_f2;
    }
    if (((temp_f1 < 0.0f) && (temp_f2 < (*((f32 *) (((s8 *) arg0) + 0x3C))))) || ((temp_f1 > 0.0f) && ((*((f32 *) (((s8 *) arg0) + 0x3C))) < temp_f2)))
    {
      temp_f1_2 = *((f32 *) (((s8 *) arg0) + 0x3C));
      *((u8 *) (((s8 *) arg0) + 0x44)) = 0U;
      *((f32 *) (((s8 *) arg0) + 0x38)) = temp_f1_2;
      if (temp_f1_2 == 0.0f)
      {
        *((s8 *) (((s8 *) arg0) + 0x34)) = 0;
      }
    }
    new_var = *((s32 *) (((s8 *) arg0) + 0x30));
    func_00362DA4(new_var, *((f32 *) (((s8 *) arg0) + 0x38)));
  }
}
