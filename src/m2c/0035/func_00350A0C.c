#include "common.h"

extern s32 D_00649910[];

s32 func_00350A0C(s32 arg0)
{
  s32 var_v0;
  s32 *new_var;
  var_v0 = 1;
  if (arg0 == 0)
  {
    goto block_2;
  }
  var_v0 = *(new_var = &D_00649910[arg0 - -0x21]);
  block_2:
  return var_v0;

}
