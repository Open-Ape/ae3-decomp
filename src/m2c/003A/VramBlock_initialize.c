#include "common.h"

/* Sets up the record for a piece of video memory: linked only with itself in all four lists, no owner, no size. */
s32 VramBlock_initialize(void *arg0)
{
  s32 var_t6;
  void *var_t7;
  var_t6 = 3;
  var_t7 = arg0;
  do
  {
    *((void **) (((s8 *) var_t7) + 0)) = arg0;
    var_t6 -= 1;
    *((void **) (((s8 *) var_t7) + 4)) = arg0;
    var_t7 += 8;
  }
  while (var_t6 >= 0);
  *((s32 *) (((s8 *) arg0) + 0x20)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x24)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x28)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x2C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x30)) = 0;
  return 0;
}
