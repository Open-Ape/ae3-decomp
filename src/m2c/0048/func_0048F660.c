#include "common.h"

void func_0048F660(s32 arg0, s32 arg1, u32 arg2)
{
  int new_var;
  new_var = arg1 & 0xFF;
  if (arg2 < 2U)
  {
    *((s8 *) (((s8 *) ((arg2 * 0x4C) + arg0)) + 0x11D)) = (s8) new_var;
  }
}
