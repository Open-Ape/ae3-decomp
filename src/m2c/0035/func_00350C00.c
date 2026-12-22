#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00697D08;

s32 func_00350C00(s32 arg0)
{
  int new_var;
  M2C_UNK *new_var2;
  new_var = arg0;
  return *(new_var + (new_var2 = &D_00697D08));
  new_var = new_var * 4;
}
