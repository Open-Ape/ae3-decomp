#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_0036F18C(void *arg0)
{
  void *temp_a0;
  void *temp_s1;
  void *new_var;
  void *var_s0;
  temp_a0 = *((void **) (((s8 *) arg0) + 8));
  var_s0 = temp_a0;
  if (temp_a0 != 0)
  {
    do
    {
      new_var = *((void **) (((s8 *) var_s0) + 0x14));
      temp_s1 = new_var;
      if (var_s0 != 0)
      {
        func_0036F06C(var_s0);
        func_0041A3B0(var_s0);
      }
      var_s0 = temp_s1;
    }
    while (temp_s1 != 0);
  }
  *((void **) (((s8 *) arg0) + 8)) = 0;
}
