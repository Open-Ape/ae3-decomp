#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B170();                            /* extern */
extern M2C_UNK D_006AE5A0;

void func_0022D484(void *arg0)
{
  M2C_UNK *new_var;
  u8 sp[0x10];
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  new_var = &D_006AE5A0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = new_var;
  func_0020B170(arg0);
}
