#include "common.h"

s32 func_003B76D0(void *arg0, void *arg1)
{
  s32 *new_var;
  new_var = ((s8 *) arg0) + 0x828;
  *new_var = arg1;
  new_var = (s32 *) (((s8 *) arg0) + 0x818);
  *new_var = (s32) (*((s32 *) (((s8 *) arg1) + 0xC)));
  return 0;
}
