#include "common.h"

void **func_0027CCFC(void *, s32);

void func_0027D0D4(void *owner, s32 id, s32 arg2)
{
  int new_var;
  new_var = arg2 & 0xFF;
  *((s8 *) (((s8 *) func_0027CCFC(owner, id)) + 0x40)) = (s8) new_var;
}
