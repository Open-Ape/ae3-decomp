#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_0076A518;

s32 sceSifSetSysCmdBuffer(s32 arg0, s32 arg1)
{
  M2C_UNK *new_var;
  M2C_UNK *new_var2;
  s32 temp_v0;
  new_var2 = &D_0076A518;
  temp_v0 = *((s32 *) (((s8 *) new_var2) + 0xC));
  *((s32 *) (((s8 *) (&D_0076A518)) + 0x10)) = arg1;
  new_var = &D_0076A518;
  *((s32 *) (((s8 *) new_var) + 0xC)) = arg0;
  return temp_v0;
}
