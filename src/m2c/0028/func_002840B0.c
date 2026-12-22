#include "common.h"

extern void *D_00649DC0;

u8 func_002840B0(unsigned int arg0)
{
  u8 temp_v0;
  temp_v0 = *((u8 *) (((s8 *) D_00649DC0) + 0x350));
  *((u8 *) (((s8 *) D_00649DC0) + 0x350)) = arg0;
  return temp_v0;
}
