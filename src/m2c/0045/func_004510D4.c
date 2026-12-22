#include "common.h"
#include "m2c_macros.h"

s32 func_00450C98();                                /* extern */
extern M2C_UNK D_006BA240;
extern M2C_UNK D_006BA308;
extern M2C_UNK D_006BA310;

M2C_UNK *func_004510D4(void *arg0)
{
  M2C_UNK *var_v0;
  if (!(func_00450C98(arg0) != 0))
  {
    var_v0 = &D_006BA240;
  }
  else
    if ((*((u8 *) (((s8 *) arg0) + 0x31))) != 0)
  {
    var_v0 = &D_006BA308;
  }
  else
  {
    var_v0 = &D_006BA310;
  }
  return var_v0;
}
