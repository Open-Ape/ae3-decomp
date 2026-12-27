#include "common.h"

/* Puts the bars at the edges of the screen back to the start of their opening. */
void mgsSaveScreen_resetBorder(s32 arg0, s32 arg1)
{
  int new_var;
  s32 var_t6;
  void *temp_t7;
  var_t6 = 0;
  do
  {
    new_var = var_t6;
    new_var = arg1 + (new_var * 0x10);
    temp_t7 = new_var;
    var_t6 += 1;
    *((s32 *) (((s8 *) temp_t7) + 8)) = 0;
  }
  while (var_t6 < 3);
}
