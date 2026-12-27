#include "common.h"

extern void *D_006931D0;

/* Tells the game over scene to go back to the last area at its next update. */
void MGSGameoverScene_requestContinue(void)
{
  *((s32 *) (((s8 *) D_006931D0) + 0xC)) = 2;
  *((s8 *) (((s8 *) D_006931D0) + 0x10)) = 1;
}
