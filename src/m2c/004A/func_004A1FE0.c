#include "common.h"

s32 func_004A1FE0(void *arg0)
{
  s32 temp_t7;
  temp_t7 = (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x10))) + 0x1A0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = temp_t7;
  *((s32 *) (((s8 *) arg0) + 0x10)) = temp_t7;
  return 0;
}
