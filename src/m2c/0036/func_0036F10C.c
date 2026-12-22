#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0036F10C(void *arg0)
{
  M2C_UNK *temp_t6;
  M2C_UNK *var_v0;
  temp_t6 = *((M2C_UNK **) (((s8 *) arg0) + 0xC));
  var_v0 = 0;
  if (temp_t6 != 0)
  {
    *((M2C_UNK **) (arg0 + 0xC)) = (M2C_UNK *) (*temp_t6);
    var_v0 = temp_t6;
  }
  return var_v0;
}
