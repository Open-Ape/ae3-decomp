#include "common.h"

extern void *D_00693A58;

/* Starts a new walk through all items on the ground; called every time the player looks for items to pick up. */
void mgsItems_beginSearch(void)
{
  if (D_00693A58 != 0)
  {
    *((s32 *) (((s8 *) D_00693A58) + 0x60)) = 0;
    *((s32 *) (((s8 *) D_00693A58) + 0x64)) = 0;
  }
}
