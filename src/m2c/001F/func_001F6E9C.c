#include "common.h"

void func_001F6E9C(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = ((s8 *) (arg0 + (arg1 * 4))) + 0x54;
  *((s32 *) new_var) = arg2;
}
