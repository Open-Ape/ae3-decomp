#include "common.h"

void func_001F7B18(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  *((s32 *) (0xC + ((s8 *) arg0))) = arg1;
  *((s32 *) (((s8 *) arg0) + 0x10)) = arg2;
  *((s32 *) (((s8 *) arg0) + 0x14)) = arg3;
}
