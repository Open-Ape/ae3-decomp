#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_006271F8(void *);                      /* extern */
void func_00542274(void *arg1, M2C_UNK);            /* static */

void func_00541330(s32 arg0, void *arg1)
{
  void *temp_s0;
  void *temp_a0;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    if (var_s1)
    {
    }
    else
    {
      var_s1 = arg1;
    }
    do
    {
      func_00541330(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_006271F8(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_00542274(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
