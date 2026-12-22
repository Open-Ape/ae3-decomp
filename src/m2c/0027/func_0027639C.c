#include "common.h"
#include "m2c_macros.h"

s32 func_0023CE90(s32);                             /* extern */
s128 *func_00275FF8(void *);                        /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */

s128 *func_0027639C(s128 *arg0, void *arg1, s32 arg2)
{
  int new_var2;
  s32 temp_s1;
  s128 *new_var;
  s128 *temp_s3;
  temp_s1 = func_0023CE90(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg1) + 0x1C)))) + 0xFC)));
  temp_s3 = func_00275FF8(arg1);
  new_var = arg0;
  new_var2 = temp_s1 + (arg2 << 6);
  func_00441F40(arg0);
  func_00441F70(new_var, temp_s3, new_var2);
  return arg0;
}
