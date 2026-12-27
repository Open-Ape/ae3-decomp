#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Returns how many bytes of packet memory would be left if the packet ended at the given address. No caller in the game. */
s32 I3dRender_getFreeMemoryAbove(void *arg0, s32 arg1)
{
  s32 temp_a1;
  temp_a1 = ((u32) (arg1 * 0x10)) >> 4;
  temp_a1 = (((u32) ((*((s32 *) (((s8 *) arg0) + 0x18))) * 0x10)) >> 4) - temp_a1;
  return (temp_a1 < 0) ? (0) : (temp_a1);
}
