#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004CED4C(void *, M2C_UNK);             /* extern */

void func_004CEC98(s32 arg0, void *arg1)
{
  void *temp_s0;
  if (arg1 != 0)
  {
    arg1 = arg1;
    do
    {
      func_004CEC98(arg0, *((void **) (((s8 *) arg1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) arg1) + 8));
      func_004CED4C(arg1, 1);
      arg1 = temp_s0;
    }
    while (temp_s0 != 0);
  }
}
