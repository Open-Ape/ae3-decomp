#include "common.h"

void func_00531CD0(void *arg0)
{
  s32 var_t6;
  void *var_a0;
  var_a0 = arg0;
  var_t6 = 5;
  do
  {
    var_t6 -= 1;
    if ((*((u8 *) (((s8 *) var_a0) + 0x4C))) == 0)
    {
      *((s8 *) (((s8 *) var_a0) + 0x4E)) = (*((s8 *) (((s8 *) var_a0) + 0x4D)) = 1);
    }
    var_a0 += 0x10;
  }
  while (var_t6 >= 0);
}
