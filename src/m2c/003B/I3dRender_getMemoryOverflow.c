#include "common.h"

/* Returns by how many bytes the packet memory of this frame was exceeded, 0 if everything fits. No caller in the game. */
s32 I3dRender_getMemoryOverflow(void *arg0)
{
  s32 new_var2;
  s32 *new_var;
  new_var = (s32 *) (((s8 *) arg0) + 0x18);
  new_var2 = *new_var;
  new_var2 = ((u32) (new_var2 * 0x10)) >> 4;
  new_var2 = new_var2 - (((u32) ((*((s32 *) (((s8 *) arg0) + 0x14))) * 0x10)) >> 4);
  return (new_var2 >= 0) ? (0) : (-new_var2);
}
