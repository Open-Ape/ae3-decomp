#include "common.h"
#include "m2c_macros.h"

void **func_0041B800(M2C_UNK);                      /* extern */

void func_0024D9EC(void ***arg0)
{
  u8 sp[0x10];
  void **temp_v0;
  temp_v0 = func_0041B800(0x10);
  *((void **) (((s8 *) temp_v0) + 0)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *arg0 = temp_v0;
}
