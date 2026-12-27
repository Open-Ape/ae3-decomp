#include "common.h"

extern s32 D_0074F840;

/* Sets the volume of a whole sound bank, 0 to 127, and returns the previous one. */
s32 vab_setVolume(s32 arg0, s32 arg1)
{
  s32 *new_var;
  s32 temp_v0;
  int new_var3;
  void *temp_a0;
  s32 new_var2;
  new_var = &D_0074F840;
  new_var3 = 0x10;
  temp_a0 = new_var;
  temp_a0 = (arg0 * 0x2C) + temp_a0;
  temp_v0 = *((s32 *) (((s8 *) temp_a0) + new_var3));
  new_var2 = (*((s32 *) (((s8 *) temp_a0) + 0x10)) = arg1);
  return temp_v0;
}
