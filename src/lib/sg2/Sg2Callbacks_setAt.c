#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00746E40;
extern M2C_UNK Sg2Callbacks_empty;

s32 Sg2Callbacks_setAt(s32 arg0, s32 arg1)
{
  M2C_UNK *new_var;
  s32 var_v0;
  void *temp_t6;
  new_var = &D_00746E40;
  temp_t6 = new_var;
  temp_t6 = (arg0 * 8) + temp_t6;
  var_v0 = -1;
  if ((*((s32 *) (((s8 *) temp_t6) + 0))) == (&Sg2Callbacks_empty))
  {
    *((s32 *) (((s8 *) temp_t6) + 0)) = arg1;
    var_v0 = arg0;
    *((s32 *) (((s8 *) temp_t6) + 4)) = 0;
  }
  return var_v0;
}
