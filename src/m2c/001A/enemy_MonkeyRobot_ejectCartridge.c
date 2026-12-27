#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_MonkeyRobotCartridge_launch(void *, s32, s32, s32);

/* Launches a casing in the first free slot and returns failure if all sixteen are occupied. */
s32 enemy_MonkeyRobot_ejectCartridge(void *arg0, s32 arg1, s32 arg2)
{
  s32 var_t4;
  void *new_var;
  s32 var_v0;
  void *temp_t7;
  var_t4 = 0;
  loop_1:
  temp_t7 = arg0 + (var_t4 * 0xB0);

  new_var = temp_t7 + 0xDE0;
  var_t4 += 1;
  if ((*((s32 *) (((s8 *) temp_t7) + 0xE84))) == 0)
  {
    enemy_MonkeyRobotCartridge_launch(new_var, *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x38)))) + 0x18)), arg1, arg2);
    var_v0 = 1;
  }
  else
    if (var_t4 >= 0x10)
  {
    var_v0 = 0;
  }
  else
  {
    goto loop_1;
  }
  return var_v0;
}
