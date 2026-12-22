#include "common.h"
#include "m2c_macros.h"

void func_005B8180(void *arg1, M2C_UNK);            /* static */

void func_005B8114(s32 arg0, void *arg1)
{
  void *temp_a0;
  void *temp_s0;
  if (arg1 != 0)
  {
    arg1 = arg1;
    do
    {
      func_005B8114(arg0, *((void **) (((s8 *) arg1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) arg1) + 8));
      func_005B7DE4(arg1 + 0x10);
      temp_a0 = arg1;
      arg1 = temp_s0;
      func_005B8180(temp_a0, 1);
    }
    while (temp_s0 != 0);
  }
}
