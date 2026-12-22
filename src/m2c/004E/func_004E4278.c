#include "common.h"

void func_004E4278(s32 arg0, s32 arg1, u32 arg2)
{
  int new_var;
  if (arg2 < 2U)
  {
    new_var = arg1 & 0xFF;
    *((s8 *) (((s8 *) ((arg2 * 0x4C) + arg0)) + 0xF0)) = (s8) new_var;
  }
}
