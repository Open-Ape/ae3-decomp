#include "common.h"

s32 func_001F1210(s32 arg0)
{
  u32 temp_a0;
  u32 temp_a0_2;
  u32 temp_t5;
  temp_a0_2 = arg0 & 0xFFFF;
  arg0++;
  arg0--;
  temp_t5 = temp_a0_2 >> 8;
  temp_a0 = temp_a0_2 & 0xFF;
  if (((((u32) (temp_t5 - 0x21)) < 0x5EU) && (temp_a0 >= 0x21U)) && (temp_a0 < 0x7FU))
  {
    return (((temp_t5 * 0x5E) + temp_a0) - 0xC3F) & 0xFFFF;
  }
  return 0;
}
