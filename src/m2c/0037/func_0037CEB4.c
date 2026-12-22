#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */

void func_0037CEB4(void *arg0, s32 arg1)
{
  u8 sp[0x10];
  void *temp_v0;
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
  temp_v0 = func_0041B800(0xC);
  *((void **) (((s8 *) arg0) + 4)) = temp_v0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
}
