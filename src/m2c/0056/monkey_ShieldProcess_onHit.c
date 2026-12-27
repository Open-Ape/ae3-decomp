#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Blocks a hit while the shield is up and remembers who struck; otherwise the hit goes through. */
s32 monkey_ShieldProcess_onHit(void *arg0, s32 arg1)
{
  s32 var_a1;
  s32 var_v0;
  s8 *new_var;
  var_a1 = arg1;
  var_v0 = 0;
  if ((*((u8 *) (((s8 *) arg0) + 0x3D))) != 0)
  {
    new_var = ((s8 *) arg0) + 0x40;
    if (var_a1 == 0)
    {
      if (new_var)
      {
        var_a1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 4)))) + 4));
      }
      else
      {
        var_a1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 4)))) + 4));
      }
    }
    *((s32 *) new_var) = var_a1;
    var_v0 = 2;
  }
  return var_v0;
}
