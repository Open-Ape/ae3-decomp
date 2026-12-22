#include "common.h"

s32 func_003B3CB0(void *arg0)
{
  s32 new_var2;
  s32 *new_var;
  new_var = (s32 *) (((s8 *) arg0) + 0x18);
  new_var2 = *new_var;
  new_var2 = ((u32) (new_var2 * 0x10)) >> 4;
  new_var2 = new_var2 - (((u32) ((*((s32 *) (((s8 *) arg0) + 0x14))) * 0x10)) >> 4);
  return (new_var2 >= 0) ? (0) : (-new_var2);
}
