#include "common.h"
#include "m2c_macros.h"

s32 func_00519EC8(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_00519EF8(s32, s32, M2C_UNK);           /* extern */

void func_002792DC(void **arg0)
{
  s32 temp_s0;
  s32 temp_s2;
  s32 new_var;
  void *temp_s1;
  temp_s1 = *arg0;
  temp_s0 = *((s32 *) (((s8 *) temp_s1) + 4));
  temp_s2 = *((s32 *) (((s8 *) temp_s1) + 0));
  func_00519EF8(func_00519EC8(temp_s0, temp_s0, temp_s2, 0), new_var = *((s32 *) (((s8 *) temp_s1) + 4)), 0);
  *((s32 *) (((s8 *) temp_s1) + 4)) = (s32) ((*((s32 *) (((s8 *) temp_s1) + 4))) - ((((s32) (temp_s0 - temp_s2)) >> 4) * 0x10));
}
