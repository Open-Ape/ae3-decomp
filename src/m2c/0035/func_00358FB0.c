#include "common.h"
#include "m2c_macros.h"

s32 func_005B47D0(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_005B4838(s32, s32, M2C_UNK);           /* extern */

void func_00358FB0(void *arg0)
{
  s32 temp_s0;
  void *temp_s1;
  s32 temp_s2;
  int new_var2;
  s8 *new_var;
  temp_s1 = *((void **) (((s8 *) arg0) + 8));
  new_var = (s8 *) temp_s1;
  temp_s0 = *((s32 *) (new_var + 0x124));
  temp_s2 = *((s32 *) (new_var + 0x120));
  func_005B4838(func_005B47D0(temp_s0, temp_s0, temp_s2, 0), (((((*((s32 *) (((s8 *) temp_s1) + 0x124))) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & (new_var2 = 0xFFFFFFFFFFFFFFFFu)) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu, 0);
  *((s32 *) (new_var + 0x124)) = (s32) ((*((s32 *) (new_var + 0x124))) - (((((s32) (temp_s0 - temp_s2)) >> 1) >> 1) * 4));
}
