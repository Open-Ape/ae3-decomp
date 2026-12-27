#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_007406A8;

/* Returns the address of a row in the open exdb file by its number, without a check against the end. */
s32 exdb_getRow(s32 arg0)
{
  s8 *new_var;
  new_var = (s8 *) (&D_007406A8);
  return (*((s32 *) (new_var + 4))) + (arg0 * (*((s32 *) (new_var + 0x24))));
}
