#include "common.h"
#include "m2c_macros.h"

M2C_UNK serialPutchar();

s32 kprintf_char(s32 arg0, s32 arg1, s32 arg2)
{
 do { } while (0);
  if (arg2 != 0)
  {
    serialPutchar(arg2);
  }
  return 1;
}
