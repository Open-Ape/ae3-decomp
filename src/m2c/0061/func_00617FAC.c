#include "common.h"
#include "m2c_macros.h"

s32 strcmp(M2C_UNK *, M2C_UNK *);                   /* extern */
extern M2C_UNK D_0071DC10;

s32 func_00617FAC(s32 arg0)
{
  M2C_UNK **temp_t7;
  s32 temp_s1;
  s32 var_v0;
  u32 var_s0;
  var_s0 = 0;
  loop_1:
  temp_s1 = var_s0 * 8;

  temp_t7 = (M2C_UNK **) (((s8 *) &D_0071DC10) + temp_s1);
  var_s0 += 1;
  if (strcmp(*temp_t7, arg0 + 0x1C) == 0)
  {
    var_v0 = *((s32 *) ((((s8 *) &D_0071DC10) + temp_s1) + 4));
  }
  else
    if (var_s0 >= 0xEU)
  {
 do { } while (0);
    var_v0 = 0;
  }
  else
  {
    goto loop_1;
  }
  return var_v0;
}
