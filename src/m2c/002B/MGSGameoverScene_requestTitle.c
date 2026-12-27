#include "common.h"

extern void *D_006931D0;

/* Tells the game over scene to go to the title of Mesal Gear Solid at its next update. */
void MGSGameoverScene_requestTitle(void)
{
  s8 *new_var;
  new_var = (s8 *) D_006931D0;
  *((s8 *) (new_var + 0x10)) = 0;
  *((s32 *) (new_var + 0xC)) = 2;
}
