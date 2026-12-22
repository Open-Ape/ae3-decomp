#include "common.h"
#include "m2c_macros.h"

s128 **func_0041B800(M2C_UNK);                      /* extern */

void func_0035B62C(s128 ***arg0)
{
  u8 sp[0x20];
  s128 **temp_v0;
  temp_v0 = func_0041B800(0x20);
  *((s128 **) (((s8 *) temp_v0) + 0)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x1C)) = 0;
  *arg0 = temp_v0;
}
