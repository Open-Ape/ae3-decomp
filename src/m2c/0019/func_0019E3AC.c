#include "common.h"

u8 func_0019E3AC(void *arg0, void *arg1)
{
  u8 var_v0;
  void **temp_t7;
  if (((*((u8 *) (((s8 *) arg0) + 0x6D4))) != 0) || ((temp_t7 = *((void ***) (((s8 *) arg1) + 4)), (*((s32 (**)(void **)) (((s8 *) (*temp_t7)) + 8)))(temp_t7) != 5)))
  {
    var_v0 = 0;
  }
  else
  {
    *((u8 *) (((s8 *) arg0) + 0x6D4)) = 1U;
    var_v0 = 1;
  }
  return var_v0;
}
