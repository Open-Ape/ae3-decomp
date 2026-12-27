#include "common.h"

/* Shows or hides the power gauge with the ape's face and the remaining time; called at the start of a throw and when
 * the ape is let go. */
void ApeThrowGame_showGauge(void *arg0, s32 arg1)
{
  void *new_var2;
  s32 var_t6;
  s32 var_t7;
  s32 *new_var;
  var_t7 = 0;
  var_t6 = 2;
  if (!(arg1 & 0xFF))
  {
    var_t7 = 4;
    var_t6 = 4;
    *((s32 *) (((s8 *) arg0) + 0x2D8)) = 4;
  }
  *((s32 *) (((s8 *) arg0) + 0x2F0)) = var_t7;
  *((s32 *) (((s8 *) arg0) + 0x2D4)) = var_t6;
  *((s32 *) (((s8 *) arg0) + 0x2C0)) = var_t7;
  new_var = &var_t6;
  new_var2 = arg0;
  *((s32 *) (((s8 *) new_var2) + 0x2C4)) = var_t7;
  *((s32 *) (arg0 + 0x2C8)) = var_t7;
  *((s32 *) (((s8 *) arg0) + 0x2CC)) = *new_var;
  *((s32 *) (((s8 *) new_var2) + 0x2D0)) = *new_var;
  *((s32 *) (((s8 *) arg0) + 0x2E0)) = var_t7;
  *((s32 *) (((s8 *) arg0) + 0x2E4)) = var_t7;
  *((s32 *) (((s8 *) arg0) + 0x2E8)) = var_t7;
  if (1)
  {
    if (arg0 || var_t6)
    {
      *((s32 *) (((s8 *) new_var2) + 0x2EC)) = var_t7;
    }
    else
    {
      *((s32 *) (((s8 *) new_var2) + 0x2EC)) = var_t7;
    }
  }
}
