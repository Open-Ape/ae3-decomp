#include "common.h"

void func_001E0444(void *arg0, u32 arg1, s32 arg2)
{
  int new_var;
  if (arg1 < 2U)
  {
    new_var = arg2 & 0xFF;
    *((s8 *) (((s8 *) (arg1 + (*((s32 *) (((s8 *) arg0) + 0x50))))) + 0x3C)) = (s8) new_var;
  }
}
