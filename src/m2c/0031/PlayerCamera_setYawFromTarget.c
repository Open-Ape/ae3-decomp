#include "common.h"

f32 PlayerCamera_getYawFromTarget(void *, f32);

/* Sets yaw immediately relative to the target's adjusted heading, using the supplied offset in radians. */
void PlayerCamera_setYawFromTarget(void *arg0, f32 argf0)
{
  f32 *new_var;
  f32 *new_var2;
  f32 temp_f0;
  if ((*((s32 *) (((s8 *) arg0) + 0x8C))) != 0)
  {
    temp_f0 = PlayerCamera_getYawFromTarget(arg0, argf0);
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
