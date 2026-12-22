#include "common.h"

f32 func_0031DFAC(void *, f32);                                /* extern */

void func_0031E1E4(void *arg0, f32 argf0)
{
  f32 *new_var;
  f32 *new_var2;
  f32 temp_f0;
  if ((*((s32 *) (((s8 *) arg0) + 0x8C))) != 0)
  {
    temp_f0 = func_0031DFAC(arg0, argf0);
    *((s32 *) (((s8 *) arg0) + 0x220)) = 0;
    *((f32 *) (((s8 *) arg0) + 0x234)) = temp_f0;
    *((f32 *) (((s8 *) arg0) + 0x230)) = temp_f0;
 dummy_label_815375: ;
    if (arg0)
    {
      new_var2 = &temp_f0;
      new_var = new_var2;
      *((f32 *) (((s8 *) arg0) + 0x238)) = *new_var;
      *((s32 *) (0x224 + ((s8 *) arg0))) = 0;
    }
    else
    {
      new_var2 = &temp_f0;
      new_var = new_var2;
      *((f32 *) (((s8 *) arg0) + 0x238)) = *new_var;
      *((s32 *) (0x224 + ((s8 *) arg0))) = 0;
    }
  }
}
