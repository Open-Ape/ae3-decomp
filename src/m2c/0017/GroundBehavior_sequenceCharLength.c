#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Counts the bytes of the next character in the UTF-8 text of the behavior sequence from its first byte, without
 * validating the others. */
s32 GroundBehavior_sequenceCharLength(s32 arg0, u8 *arg1)
{
  s32 var_a1;
  s32 var_v0;
  var_v0 = 1;
  if (*arg1 & 0x80)
  {
    var_a1 = (u8) (*arg1);
    var_v0 = 0;
    while (var_a1 & 0x80)
    {
      var_v0 += 1;
      var_a1 = (u8) (var_a1 * 2);
    }
  }
  return var_v0;
}
