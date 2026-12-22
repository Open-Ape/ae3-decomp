#include "common.h"

s32 func_004A3250(void *arg0, s32 arg1)
{
  *((s32 *) (((s8 *) arg0) + 0x1C)) = (*((s32 *) (((s8 *) arg0) + 0x14)) = arg1);
  *((void **) (((s8 *) arg0) + 0x20)) = arg0;
  return 0;
}
