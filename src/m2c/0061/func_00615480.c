#include "common.h"

s32 func_00615480(void *arg0, void *arg1)
{
  void *temp_t7;
  s32 new_var2;
  s32 new_var;
  temp_t7 = *((void **) (((s8 *) arg0) + 4));
  new_var = *((s32 *) (((s8 *) temp_t7) + 0x94));
  new_var2 = (s32) (*((s32 *) (((s8 *) temp_t7) + 0x90)));
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) new_var;
  *((s32 *) (((s8 *) arg1) + 8)) = new_var2;
  *((s32 *) (((s8 *) arg1) + 4)) = (s32) (*((s32 *) (((s8 *) temp_t7) + 0x98)));
  return 1;
}
