#include "common.h"

/* Sets one of the two flags (0 or 1) that must both be on for the console to be drawn; other numbers are ignored. */
void ScrollConsole_setShowFlag(void *arg0, u32 arg1, s32 arg2)
{
  int new_var;
  if (arg1 < 2U)
  {
    new_var = arg2 & 0xFF;
    *((s8 *) (((s8 *) (arg1 + (*((s32 *) (((s8 *) arg0) + 0x50))))) + 0x3C)) = (s8) new_var;
  }
}
