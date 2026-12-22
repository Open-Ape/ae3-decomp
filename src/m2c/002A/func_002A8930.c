#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038DA5C(s32, M2C_UNK);                /* extern */

void func_002A8930(M2C_UNK *arg0, s32 arg1)
{
  s8 *new_var;
  arg1 = arg1 & 0xFF;
  if (arg1 != 0)
  {
    func_0038D9CC(*((s32 *) (((s8 *) arg0) + 0x88)), 4);
  }
  else
  {
    func_0038DA5C(*((s32 *) (((s8 *) arg0) + 0x88)), 4);
  }
  *((s8 *) (((s8 *) arg0) + 0x25)) = *(new_var = &arg1);
}
