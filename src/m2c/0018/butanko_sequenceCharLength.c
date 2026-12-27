#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Determines the byte width of the next sequence character from its leading byte without validating the remaining bytes. */
s32 butanko_sequenceCharLength(u8 *arg0)
{
  s32 var_a0;
  s32 var_v0;
  u8 temp_a0;
  int new_var;
  if (arg0)
  {
    temp_a0 = *arg0;
    var_v0 = 1;
  }
  else
  {
    temp_a0 = *arg0;
    var_v0 = 1;
  }
  new_var = 0xFF;
  if (temp_a0 & 0x80)
  {
    var_a0 = temp_a0 & new_var;
    var_v0 = 0;
    loop_2:
    if (var_a0 & 0x80)
    {
      var_v0 += 1;
      var_a0 = (var_a0 * 2) & new_var;
      goto loop_2;
    }

  }
  return var_v0;
}
