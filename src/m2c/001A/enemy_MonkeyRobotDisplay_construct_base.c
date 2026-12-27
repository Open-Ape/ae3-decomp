#include "common.h"
#include "m2c_macros.h"

M2C_UNK Ipicture_construct(void *);

/* Prepares two picture buffers with no pending decode during display base construction. */
void enemy_MonkeyRobotDisplay_construct_base(void *arg0)
{
  s32 var_s2;
  void *var_s0;
  var_s0 = arg0;
  var_s2 = 1;
  do
  {
    var_s2 -= 1;
    Ipicture_construct(var_s0);
    var_s0 += 0x18;
  }
  while (var_s2 != (-1));
  *((s32 *) (((s8 *) arg0) + 0x44)) = (*((s32 *) (((s8 *) arg0) + 0x30)) = 0);
}
