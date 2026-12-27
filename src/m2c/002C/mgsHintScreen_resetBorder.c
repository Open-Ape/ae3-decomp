#include "common.h"

/* Puts the bars back to the start of their animation. */
void mgsHintScreen_resetBorder(s32 arg0, s32 arg1)
{
  void *new_var2;
  s32 var_t6;
  s8 *new_var;
  void *temp_t7;
  var_t6 = 0;
  do
  {
    temp_t7 = arg1 + (var_t6 * 0x10);
    var_t6 += 1;
    new_var2 = temp_t7;
    *((s32 *) (temp_t7 = (new_var = ((s8 *) new_var2) + 8))) = 0;
  }
  while (var_t6 < 3);
}
