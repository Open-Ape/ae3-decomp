#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024E6F4(s32, M2C_UNK);                /* extern */
M2C_UNK func_0024F294(s32, M2C_UNK);                /* extern */
M2C_UNK func_0024FA04(void *, M2C_UNK);             /* extern */

void func_0025200C(void *arg0)
{
  s32 temp_a0;
  s32 temp_t7;
  s32 var_s0;
  s8 *new_var;
  s32 var_t7;
  new_var = (s8 *) arg0;
  temp_a0 = *((s32 *) (new_var + 0x10));
  if (temp_a0 != 0)
  {
    func_0024E6F4(temp_a0, 0);
  }
  var_s0 = 0;
  var_t7 = 0 * 4;
  do
  {
    var_t7 = var_s0 * 4;
    var_s0 += 1;
    temp_t7 = *((s32 *) (((s8 *) (arg0 + var_t7)) + 0x3C));
    if (temp_t7 != 0)
    {
      func_0024F294(temp_t7, 0);
    }
  }
  while (var_s0 < (var_t7 = 4));
  func_0024FA04(arg0, 0);
}
