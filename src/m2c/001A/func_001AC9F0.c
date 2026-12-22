#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00319834(void *);                      /* extern */

void func_001AC9F0(void *arg0)
{
  s32 var_s2;
  void *var_s0;
  var_s0 = arg0;
  var_s2 = 1;
  do
  {
    var_s2 -= 1;
    func_00319834(var_s0);
    var_s0 += 0x18;
  }
  while (var_s2 != (-1));
  *((s32 *) (((s8 *) arg0) + 0x44)) = (*((s32 *) (((s8 *) arg0) + 0x30)) = 0);
}
