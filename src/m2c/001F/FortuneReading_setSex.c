#include "common.h"

/* Sets the sex of the first or second person; nobody calls it. */
void FortuneReading_setSex(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = ((s8 *) (arg0 + (arg1 * 4))) + 0x54;
  *((s32 *) new_var) = arg2;
}
