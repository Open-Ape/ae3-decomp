#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);                                  /* extern */
M2C_UNK func_004CC674(void *, M2C_UNK);             /* extern */

void func_004CC614(s32 arg0, void *arg1)
{
  void *temp_s0;
  void *var_s1;
  var_s1 = arg1;
  if (var_s1 != 0)
  {
    var_s1 = arg1;
    do
    {
      func_004CC614(arg0, *((void **) (((s8 *) var_s1) - -0xC)));
      temp_s0 = *((void **) (((s8 *) var_s1) + 8));
#ifdef VERSION_SCPS_15096
      free((s32)var_s1);
#else
      func_004CC674(var_s1, 1);
#endif
      var_s1 = temp_s0;
    }
    while (temp_s0 != 0);
  }
}
