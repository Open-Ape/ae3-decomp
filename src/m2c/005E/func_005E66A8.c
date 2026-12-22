#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(void *);                               /* extern */
M2C_UNK func_006271F8(void *);                      /* extern */

void func_005E66A8(s32 arg0, void *arg1)
{
  void *temp_s0;
  if (arg1 != 0)
  {
    arg1 = arg1;
    do
    {
      func_005E66A8(arg0, *((void **) (((s8 *) arg1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) arg1) + 8));
      func_006271F8(arg1 + 0x10);
      free(arg1);
      arg1 = temp_s0;
    }
    while (temp_s0 != 0);
  }
}
