#include "common.h"

s32 func_00289774(void *arg0)
{
  s32 temp_t6;
  int new_var;
  void *temp_t4;
  temp_t4 = *((void **) (((s8 *) arg0) + 4));
  if (temp_t4 != 0)
  {
    temp_t6 = *((s32 *) (((s8 *) arg0) + 0x10));
    if (temp_t6 != (-1))
    {
      new_var = (*((s32 *) (((s8 *) temp_t4) + 0x80))) + (temp_t6 * 0x10);
      return *((s32 *) (((s8 *) new_var) + 0x14));
    }
  }
  return 0;
}
