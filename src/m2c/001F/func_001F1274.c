#include "common.h"

s32 func_001F1274(s32 arg0)
{
  arg0 = arg0 & 0xFFFF;
  return (arg0 >= 0x80U) ? (0) : (arg0 & 0xFF);
}
