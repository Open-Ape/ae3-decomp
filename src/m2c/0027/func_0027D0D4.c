#include "common.h"

void **func_0027CCFC();                             /* extern */

void func_0027D0D4(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  new_var = arg2 & 0xFF;
  *((s8 *) (((s8 *) func_0027CCFC()) + 0x40)) = (s8) new_var;
}
