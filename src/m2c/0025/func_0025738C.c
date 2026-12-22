#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00256CA8();                            /* extern */
M2C_UNK func_0038C16C(s32);                         /* extern */
extern M2C_UNK D_006AF3E0;

void func_0025738C(void *arg0)
{
  func_00256CA8(arg0);
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006AF3E0;
  func_0038C16C(arg0 + 0x30);
  *((s32 *) (((s8 *) arg0) + 0xB4)) = (*((s32 *) (((s8 *) arg0) + 0xB0)) = 0);
}
