#include "common.h"

/* Tells whether no exchange with the sound memory is running or waiting, for at least six frames; also true before the
 * first update. */
s32 SpuCache_isIdle(void **arg0)
{
  s32 var_v0;
  void *temp_a0;
  temp_a0 = *arg0;
  var_v0 = 1;
  if ((*((u8 *) (((s8 *) temp_a0) + 0x34))) != 0)
  {
    var_v0 = 0;
    if ((*((s32 *) (((s8 *) temp_a0) + 0x20))) == 0)
    {
      var_v0 = 0;
      var_v0 = ((*((s32 *) (((s8 *) temp_a0) + 0x2C))) < 6) == var_v0;
    }
  }
  return var_v0;
}
