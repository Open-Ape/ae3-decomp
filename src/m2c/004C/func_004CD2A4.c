#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004CD364(void *, M2C_UNK);             /* extern */

void func_004CD2A4(s32 arg0, void *arg1)
{
  int new_var2;
  void *temp_s0;
  s8 *new_var;
  void *var_s1;
  var_s1 = arg1;
  if (arg1 != 0)
  {
    var_s1 = arg1;
    do
    {
      new_var = ((s8 *) var_s1) + 0xC;
      func_004CD2A4(arg0, *((void **) new_var));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
      func_004CD364(var_s1, 1);
      var_s1 = temp_s0;
    }
    while (new_var2 = temp_s0 != 0);
  }
}
