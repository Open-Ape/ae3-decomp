#include "common.h"

s32 func_0052C70C(void *arg0, s32 arg1)
{
  s32 temp_t7;
  temp_t7 = *((s32 *) (((s8 *) arg0) + 0x1f0));
  return temp_t7 ? temp_t7 + (arg1 << 5) : 0;
}
