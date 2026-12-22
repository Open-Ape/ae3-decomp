#include "common.h"

s32 func_001700CC(void *arg0, s32 *arg1)
{
  s32 new_var;
  s32 *new_var2;
  s32 new_var3;
  void *temp_t7;
  temp_t7 = *((void **) (((s8 *) arg0) + 4));
  new_var3 = *((s32 *) (((s8 *) temp_t7) + 0x16c));
  new_var2 = (s32 *) (((s8 *) temp_t7) + 0x168);
  new_var = *new_var2;
  *arg1 = new_var3;
  return new_var;
}
