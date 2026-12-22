#include "common.h"
#include "m2c_macros.h"

s32 func_0010F760(s32);                             /* extern */
void **func_0020B130(s128 *);                       /* extern */
s32 func_00450C48();                                /* extern */
M2C_UNK strcpy(M2C_UNK *, s32);                     /* extern */
extern M2C_UNK D_006BA018;

M2C_UNK *func_00450E70(s32 arg0, M2C_UNK *arg1)
{
  M2C_UNK *var_t7;
  int new_var;
  new_var = func_00450C48(arg0) != 0;
  var_t7 = &D_006BA018;
  if (new_var)
  {
    strcpy(arg1, func_0010F760(*((s32 *) (((s8 *) func_0020B130(arg0 + 0x10)) + 0xE0))));
    var_t7 = arg1;
  }
  return var_t7;
}
