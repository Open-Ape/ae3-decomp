#include "common.h"

void func_0027651C(void *arg0, s32 arg1)
{
  int temp_a1;
  temp_a1 = arg1 & 0xFF;
  *((s8 *) (((s8 *) arg0) + 0xA0)) = temp_a1;
  *((s8 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x1C)))) + 0x30)) = temp_a1;
}
