#include "common.h"

void func_002D0F08(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = ((s8 *) (arg1 + (arg2 * 0x10))) + 8;
  *((s32 *) new_var) = 0;
}
