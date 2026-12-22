#include "common.h"

void func_0028A464(s32 **arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = ((s8 *) ((long) ((*(*arg0)) + (arg1 * 0x10)))) + 4;
  *((s32 *) (((s8 *) (*((void **) new_var))) + 4)) = (s32) ((arg2 & 0xFF) ? (6) : (5));
}
