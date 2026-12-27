#include "common.h"

void PlayerBody_holdChain(void *arg0, s32 arg1, s32 arg2)
{
  int new_var2;
  void *temp_t7;
  void **new_var;
  new_var = &(*((void **) (((s8 *) arg0) + 0x2E4)));
  temp_t7 = *((void **) (((s8 *) ((*((s32 *) (((s8 *) (*new_var)) + 0xC))) + (arg1 * 4))) - -0x20));
  new_var2 = arg2 & 0xFF;
  if (temp_t7 != 0)
  {
    *((s8 *) (((s8 *) temp_t7) + 0x4C)) = (s8) new_var2;
  }
}
