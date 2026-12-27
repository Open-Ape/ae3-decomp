#include "common.h"

/* Sets the magazine visibility byte if its model exists. */
void enemy_MonkeyRobotMagazine_show(void *arg0, s32 arg1)
{
  int new_var;
  void *temp_t7;
  new_var = 0xA4;
  temp_t7 = *((void **) (((s8 *) arg0) + new_var));
  if ((*((void **) (((s8 *) arg0) + new_var))) != 0)
  {
    new_var = arg1 & 0xFF;
    *((s8 *) (((s8 *) temp_t7) + 0x30)) = (s8) new_var;
  }
}
