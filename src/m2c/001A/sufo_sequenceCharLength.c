#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns one for ASCII or counts leading one bits in the first byte to determine the character width. */
s32 sufo_sequenceCharLength(u8 *arg0)
{
  s32 var_a0;
  s32 var_v0;
  var_v0 = 1;
  if (*arg0 & 0x80)
  {
    var_a0 = (u8) (*arg0);
    var_v0 = 0;
    while (var_a0 & 0x80)
    {
      var_v0 += 1;
      var_a0 = (u8) (var_a0 * 2);
    }
  }
  return var_v0;
}
