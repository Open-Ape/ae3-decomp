#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns one for ASCII or counts leading one bits in the first byte to determine the character width. */
s32 srb_sequenceCharLength(u8 *arg0)
{
  s32 var_a0;
  unsigned int new_var;
  s32 var_v0;
  int temp_a0;
  if (arg0)
  {
    temp_a0 = *arg0;
    new_var = 1;
    var_v0 = new_var;
  }
  else
  {
    temp_a0 = *arg0;
    new_var = 1;
    var_v0 = new_var;
  }
  if (temp_a0 & 0x80)
  {
    var_a0 = temp_a0 & 0xFF;
    var_v0 = 0;
    loop_2:
    if (var_a0 & 0x80)
    {
      var_v0 += 1;
      var_a0 = (var_a0 * 2) & 0xFF;
      goto loop_2;
    }

  }
  return var_v0;
}
