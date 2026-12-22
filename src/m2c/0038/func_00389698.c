#include "common.h"

s32 func_00389698(void *arg0, s32 arg1)
{
  return (((((u8) (*((u8 *) (((s8 *) arg0) + 0x70)))) & 0xFFFFFFFFu) & 0xFFFFFFFFu) >> (arg1 - 1)) & 1;
}
