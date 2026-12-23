#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5170;

s32 boss_FakeSpecter_getStateName(s32 arg0, s32 arg1)
{
  int new_var;
  new_var = arg1;
  if (new_var <= 0)
  {
    return *(new_var + (&D_006A5170));
    new_var = new_var * 4;
  }
  return 0;
}
