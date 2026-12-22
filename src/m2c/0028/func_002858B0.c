#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_0051FC80(M2C_UNK **, void *);          /* extern */

void func_002858B0(M2C_UNK ***arg0, s32 arg1)
{
  u8 sp[0x10];
  M2C_UNK **temp_v0;
  temp_v0 = func_0041B800(0x10);
  func_0051FC80(temp_v0, sp);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = arg1;
  *arg0 = temp_v0;
}
