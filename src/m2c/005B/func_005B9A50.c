#include "common.h"

s32 func_005B9A50(void ***arg0, s32 arg1, s32 arg2)
{
  s32 var_t5;
  void ***var_a0;
  char new_var;
  void ***var_t7;
  void **var_t6;
  void *var_t7_2;
  var_a0 = arg0;
  var_t7 = var_a0;
  loop_1:
  var_t5 = 0x7F;

  if (var_t7 != arg1)
  {
    var_t6 = *var_t7;
    new_var = 4;
    do
    {
      var_t7_2 = *var_t6;
      loop_4:
      if (var_t7_2 != 0)
      {
        var_t7_2 = *((void **) (((s8 *) var_t7_2) + 0x24));
        goto loop_4;
      }

      new_var = 1;
      var_t5 -= new_var;
      var_t6 += new_var;
    }
    while (var_t5 >= 0);
    var_t7 = var_a0 + new_var;
    var_a0 = var_t7;
    goto loop_1;
  }
  return arg2;
}
