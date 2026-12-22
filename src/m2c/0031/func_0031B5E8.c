#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */

s32 func_0031B5E8(void *arg0)
{
  s32 var_v0;
  s8 *new_var;
  s32 new_var2;
  var_v0 = 0;
  new_var = (s8 *) arg0;
  if ((*((u8 *) (new_var + 0x151))) == 0)
  {
    var_v0 = 0;
    var_v0 = ((*((s32 *) (((s8 *) arg0) + 0x14C))) < (new_var2 = *((s32 *) (((s8 *) arg0) + 0x144)))) == var_v0;
  }
  return var_v0;
}
