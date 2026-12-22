#include "common.h"

s32 func_0026EA48(void **arg0, s32 arg1)
{
  s32 new_var;
  s8 *new_var2;
  new_var = arg1;
  new_var2 = ((s8 *) ((*((s32 *) (((s8 *) (*arg0)) + 0x48))) + (new_var * 0x30))) + 0x24;
  return *((s32 *) new_var2);
}
