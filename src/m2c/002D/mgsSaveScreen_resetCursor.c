#include "common.h"

/* Puts the cursor picture of one save file back to the start of its animation. */
void mgsSaveScreen_resetCursor(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = ((s8 *) (arg1 + (arg2 * 0x10))) + 8;
  *((s32 *) new_var) = 0;
}
