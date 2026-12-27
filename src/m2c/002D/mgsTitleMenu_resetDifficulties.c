#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Puts the pictures for normal and hard and their light effects back to the start before the difficulty is asked. */
void mgsTitleMenu_resetDifficulties(s32 arg0, s32 arg1)
{
  int new_var;
  s32 var_t5;
  void *temp_t7;
  var_t5 = 0;
  do
  {
    new_var = arg1 + 8;
    temp_t7 = (var_t5 * 0x10) + new_var;
    var_t5 += 1;
    *((s32 *) (((s8 *) temp_t7) + 0)) = 0;
    *((s32 *) (((s8 *) temp_t7) + 0x20)) = 0;
  }
  while (var_t5 < 2);
}
