#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00647A78;

s32 func_0020BA78(void)
{
  M2C_UNK *new_var;
  new_var = &D_00647A78;
  return ((s32) ((*((s32 *) (((s8 *) new_var) + 4))) - (*((s32 *) (((s8 *) new_var) + 0))))) >> 2;
}
