#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_003447B0(s32);                             /* extern */

void *func_0033FC64(void *arg0, s32 arg1)
{
  unsigned int temp_v0;
  void *var_v0;
  unsigned int new_var;
  temp_v0 = func_003447B0(arg1);
  if (temp_v0 != (-1))
  {
    new_var = (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 4)))) + 0x40))) + (temp_v0 * 4);
    var_v0 = *((void **) (((s8 *) new_var) + 0x404));
  }
  else
  {
    var_v0 = 0;
  }
  return var_v0;
}
