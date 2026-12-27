#include "common.h"

/* Puts the cursor picture of one line back to the start of its animation. */
void mgsHintScreen_resetCursor(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  new_var = arg2 * 0x10;
  *((s32 *) (((s8 *) (arg1 + new_var)) + 8)) = 0;
}
