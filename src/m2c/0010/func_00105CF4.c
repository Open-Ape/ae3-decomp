#include "common.h"

s32 func_00105A28(void *, s32);                        /* extern */
s32 func_00105BD4(s32, s32 *, s32);         /* extern */
u8 *func_001C5D14(s32, s32);                        /* extern */

s32 func_00105CF4(s32 arg0, s32 arg1, s32 arg2)
{
  s32 buf[10];
  s32 i;
  u8 *base;
  s32 *new_var2;
  s32 *new_var;
  i = 0;
  new_var = func_001C5D14(arg1, arg2);
  new_var2 = buf;
  base = new_var;
  for (; i < 0xA; i++)
  {
    buf[i] = func_00105A28(base - -0x20, i);
  }

  new_var = new_var2;
  return func_00105BD4(arg0, new_var, 0xA);
}
