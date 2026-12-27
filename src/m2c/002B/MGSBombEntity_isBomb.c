#include "common.h"

extern void *D_006939CC;

/* Tells whether an object is one of the placed bombs, for things that only a bomb can damage. */
s32 MGSBombEntity_isBomb(s32 arg0)
{
  s32 var_v0;
  void *var_t7;
  var_t7 = D_006939CC;
  var_v0 = 0;
  if (var_t7 != 0)
  {
    loop_1:
    var_v0 = 1;

    if (var_t7 != arg0)
    {
      var_t7 = *((void **) (((s8 *) var_t7) + 0x8C));
      if (var_t7 != 0)
      {
        goto loop_1;
      }
      var_v0 = 0;
    }
  }
  return var_v0;
}
