#include "common.h"

extern void *D_00693A58;

void func_002C4940(void)
{
  if (D_00693A58 != 0)
  {
    *((s32 *) (((s8 *) D_00693A58) + 0x60)) = 0;
    *((s32 *) (((s8 *) D_00693A58) + 0x64)) = 0;
  }
}
