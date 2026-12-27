#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Tells whether the last queued motion has come to its end. */
s32 MotionPlayer_isOver(void *arg0)
{
  s32 var_v0;
  s8 *new_var;
  s32 new_var2;
  var_v0 = 0;
  new_var = (s8 *) arg0;
  if ((*((u8 *) (new_var + 0x151))) == 0)
  {
    var_v0 = 0;
    var_v0 = ((*((s32 *) (((s8 *) arg0) + 0x14C))) < (new_var2 = *((s32 *) (((s8 *) arg0) + 0x144)))) == var_v0;
  }
  return var_v0;
}
