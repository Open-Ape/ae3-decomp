#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00697D00;

s32 playerFile_getCharacter(s32 arg0)
{
  return *(arg0 + (&D_00697D00));
  arg0 = arg0 * 4;
}
