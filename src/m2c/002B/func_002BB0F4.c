#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_007406A8;

s32 func_002BB0F4(s32 arg0)
{
  s8 *new_var;
  new_var = (s8 *) (&D_007406A8);
  return (*((s32 *) (new_var + 4))) + (arg0 * (*((s32 *) (new_var + 0x24))));
}
