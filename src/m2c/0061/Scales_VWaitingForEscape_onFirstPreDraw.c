#include "common.h"
#include "m2c_macros.h"

M2C_UNK Animator_setMotionByName(s32, s128 *);
M2C_UNK Animator_setFirstTime(s32, f32);
f32 Timer_get(void *);

/* Starts the motion of the plate for the pressed position when somebody has stepped on the scales. */
void Scales_VWaitingForEscape_onFirstPreDraw(void *arg0)
{
  s32 temp_s1;
  void *temp_a0;
  s8 *new_var;
  void *temp_a1;
  temp_a1 = *((void **) (((s8 *) arg0) + 0x14));
  temp_s1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) temp_a1) + 0x2D4)))) + 0xFC));
  Animator_setMotionByName(temp_s1, temp_a1 + 0x2E0);
  temp_a0 = *((void **) (((s8 *) arg0) + 0x14));
  *((s32 *) (new_var = ((s8 *) temp_a0) + 0x320)) = 0;
  Animator_setFirstTime(temp_s1, Timer_get(temp_a0 + 0x320));
}
