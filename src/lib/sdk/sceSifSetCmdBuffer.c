#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_0076A518;

s32 sceSifSetCmdBuffer(s32 arg0, s32 arg1)
{
  s8 *new_var;
  s32 temp_v0;
  new_var = (s8 *) (&D_0076A518);
  temp_v0 = *((s32 *) (new_var + 0x14));
  *((s32 *) (((s8 *) (&D_0076A518)) + 0x18)) = arg1;
  *((s32 *) (((s8 *) (&D_0076A518)) + 0x14)) = arg0;
  return temp_v0;
}
