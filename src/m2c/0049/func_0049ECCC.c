#include "common.h"

s32 func_0049ECCC(void *arg0)
{
  s32 var_v0;
  u8 *temp_t6;
  u8 temp_t5;
  u8 temp_a0;
  u8 temp_t4;
  temp_t6 = *((u8 **) (((s8 *) arg0) + 0x38));
  temp_t5 = *((u8 *) (((s8 *) arg0) + 0x3C));
  temp_t4 = *temp_t6;
  var_v0 = 0;
  if (temp_t4 < temp_t5)
  {
    *temp_t6 = temp_t5;
    goto block_2;
  }
  temp_a0 = *((u8 *) (((s8 *) arg0) + 0x3D));
  if (temp_a0 < temp_t4)
  {
    *temp_t6 = temp_a0;
    block_2:
    var_v0 = 1;

  }
  return var_v0 & 0xFF;
}
