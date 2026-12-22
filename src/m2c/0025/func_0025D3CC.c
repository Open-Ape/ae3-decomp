#include "common.h"

s32 func_0025D3CC(void *arg0, s32 arg1)
{
  unsigned char new_var;
  s32 var_v0;
  var_v0 = 0;
  new_var = arg1;
  if ((new_var & 1) & 0xFF)
  {
    var_v0 = *((s32 *) (((s8 *) arg0) + 4));
  }
  if (arg1 & 2)
  {
    var_v0 += *((s32 *) (((s8 *) arg0) + 0xC));
  }
  if (arg1 & 4)
  {
    var_v0 += *((s32 *) (((s8 *) arg0) + 0x14));
  }
  if (arg1 & 8)
  {
    var_v0 += *((s32 *) (((s8 *) arg0) + 0x18));
  }
  return var_v0;
}
