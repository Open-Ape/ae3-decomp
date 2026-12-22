#include "common.h"

extern void **D_00649DB0;

s32 func_0027A62C(void)
{
  s32 var_v0;
  void *temp_t7;
  temp_t7 = *D_00649DB0;
  if (!(temp_t7 == 0))
  {
#ifdef VERSION_SCPS_15096
    var_v0 = (*((s32 *) (((s8 *) temp_t7) + 8))) == 6;
#else
    var_v0 = (*((s32 *) (((s8 *) temp_t7) + 8))) == 0xA;
#endif
  }
  else
  {
    var_v0 = 1;
  }
  return var_v0 & 0xFF;
}
