#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084(void *, s32);                 /* extern */
s32 func_003705AC();                                /* extern */
void **func_0041B800(M2C_UNK);                      /* extern */
extern M2C_UNK D_006AD538;

void func_001E289C(void *arg0)
{
  u8 sp[0x10];
  void **temp_v0;
  func_001EF084(arg0, func_003705AC());
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006AD538;
  temp_v0 = func_0041B800(0xC);
  *((s32 *) (((s8 *) temp_v0) + 8)) = (*((s32 *) (((s8 *) temp_v0) + 4)) = (*((void **) (((s8 *) temp_v0) + 0)) = 0));
  *((void ***) (((s8 *) arg0) + 0x14)) = temp_v0;
}
