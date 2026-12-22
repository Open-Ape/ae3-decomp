#include "common.h"

extern void *D_00649DC0;

u8 func_002840D4(unsigned int arg0)
{
  u8 temp_v0;
  temp_v0 = *((u8 *) (((s8 *) D_00649DC0) + 0x352));
  *((u8 *) (((s8 *) D_00649DC0) + 0x352)) = arg0;
  return temp_v0;
}
