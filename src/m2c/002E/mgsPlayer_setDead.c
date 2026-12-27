#include "common.h"

extern void *D_00693D28;

/* Marks that the player has died, so that the next try begins with full health instead of the saved one. */
void mgsPlayer_setDead(s32 arg0)
{
  int new_var;
  if (D_00693D28 != 0)
  {
    new_var = arg0 & 0xFF;
#ifdef VERSION_SCPS_15096
    *((s8 *) (((s8 *) D_00693D28) + 0x753)) = (s8) new_var;
#else
    *((s8 *) (((s8 *) D_00693D28) + 0x757)) = (s8) new_var;
#endif
  }
}
