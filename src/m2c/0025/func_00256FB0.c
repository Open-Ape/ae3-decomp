#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00256F90(void *, s32, s32, s8);        /* extern */

void func_00256FB0(void *arg0, s8 arg1)
{
  s32 var_a2;
  s32 var_s0;
  s8 var_a3;
  void *var_a0;
  var_a0 = arg0;
  var_a3 = arg1;
  var_a2 = 0;
  if ((*((s32 *) (((s8 *) var_a0) + 0x18))) > 0)
  {
    do
    {
      var_s0 = 0;
      if ((*((s32 *) (((s8 *) var_a0) + 0x14))) > 0)
      {
        var_s0 = 0;
        do
        {
          func_00256F90(var_a0, var_s0, var_a2, var_a3);
          var_s0 += 1;
          var_s0 = var_s0;
        }
        while (var_s0 < (*((s32 *) (((s8 *) var_a0) + 0x14))));
      }
      var_a2 += 1;
    }
    while (var_a2 < (*((s32 *) (((s8 *) var_a0) + 0x18))));
  }
}
