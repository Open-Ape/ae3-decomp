#include "common.h"
#include "m2c_macros.h"

void func_005D9760(void *arg1, M2C_UNK);            /* static */

void func_005D9694(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (var_s1 != 0)
  {
    var_s1 = arg1;
    do
    {
      func_005D9694(arg0, *((void **) (((s8 *) var_s1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_005D9428(var_s1 + 0x10);
      temp_a0 = var_s1;
      var_s1 = temp_s0;
      func_005D9760(temp_a0, 1);
      if ((!temp_s0) && (!temp_s0))
      {
      }
    }
    while (temp_s0 != 0);
  }
}
