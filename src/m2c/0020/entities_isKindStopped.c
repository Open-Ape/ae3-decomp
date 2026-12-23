#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00647A5C;

s32 entities_isKindStopped(s32 arg0)
{
  int new_var;
  new_var = 1 << arg0;
  return ((*((s32 *) (((s8 *) D_00647A5C) + 0x408))) & new_var) == 0;
}
