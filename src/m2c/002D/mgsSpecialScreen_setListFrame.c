#include "common.h"

/* Puts all pictures of the list to the same frame of their animation. */
void mgsSpecialScreen_setListFrame(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_t6;
  void *temp_t7;
  void *new_var;
  var_t6 = 0;
  do
  {
    temp_t7 = arg1 + (var_t6 * 0x10);
    var_t6 += 1;
    new_var = temp_t7;
    temp_t7 = ((s8 *) new_var) + 8;
    *((s32 *) temp_t7) = arg2;
  }
  while (var_t6 < 8);
}
