#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8();       /* extern */

void func_00444AEC(void *arg0)
{
  void *new_var;
#ifdef VERSION_SCPS_15096
  new_var = arg0;
  if ((*((s32 *) (((s8 *) arg0) + 0x58))) == 0x10)
#else
  new_var = arg0 + 0x10;
  if ((*((s32 *) (((s8 *) arg0) + 0x68))) == 0x10)
#endif
  {
    goto block_3;
  }
  func_001043E8(new_var, 0xF, 1);
  return;
  block_3:
  return;

}
