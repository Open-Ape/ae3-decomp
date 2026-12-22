#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_005B0894(M2C_UNK **, s32, s32, f32);   /* extern */
extern M2C_UNK D_006B3DA8;

M2C_UNK **func_00356940(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
  M2C_UNK *new_var;
  M2C_UNK **temp_v0;
  temp_v0 = func_0041B800(0x70);
  new_var = &D_006B3DA8;
  func_005B0894(temp_v0, arg1, arg2, *((f32 *) (((s8 *) arg3) + 0x20)));
  *temp_v0 = new_var;
  return temp_v0;
}
